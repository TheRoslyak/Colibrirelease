#include "device_client.h"
#include "json_helpers.h"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <thread>

static std::mt19937& rng() {
    static std::mt19937 gen(std::random_device{}());
    return gen;
}

static double randomDouble(double lo, double hi) {
    return std::uniform_real_distribution<double>(lo, hi)(rng());
}

static int randomInt(int lo, int hi) {
    return std::uniform_int_distribution<int>(lo, hi)(rng());
}

DeviceClient::DeviceClient() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cerr << "WSAStartup failed: " << WSAGetLastError() << "\n";
    }
}

DeviceClient::~DeviceClient() {
    disconnect();
    WSACleanup();
}

void DeviceClient::run() {
    m_running = true;

    while (m_running) {
        std::cout << "Connecting to " << kHost << ":" << kPort << "...\n";

        if (!connectToServer()) {
            std::cerr << "Connection failed. Retrying in "
                      << kReconnectMs / 1000 << "s...\n";
            std::this_thread::sleep_for(
                std::chrono::milliseconds(kReconnectMs));
            continue;
        }

        std::cout << "Connected. Waiting for handshake...\n";

        if (!waitForHandshake()) {
            std::cerr << "Handshake failed. Reconnecting...\n";
            disconnect();
            std::this_thread::sleep_for(
                std::chrono::milliseconds(kReconnectMs));
            continue;
        }

        std::cout << "Handshake complete. Waiting for monitoring...\n";
        m_started = false;

        regenerateMetrics();
        auto lastRefresh = std::chrono::steady_clock::now();
        int packetsSinceLog = 0;
        int sendCycle = 0;

        while (m_running) {
            if (!checkForServerCommand()) {
                std::cerr << "Connection lost. Reconnecting...\n";
                break;
            }

            if (!m_started) {
                std::this_thread::sleep_for(std::chrono::milliseconds(200));
                continue;
            }

            auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                now - lastRefresh).count();
            if (elapsed >= kMetricsRefreshMs) {
                regenerateMetrics();
                lastRefresh = now;
            }

            std::string json;
            ++packetsSinceLog;
            ++sendCycle;

            bool doLog = (packetsSinceLog >= randomInt(15, 30));
            if (doLog) {
                json = generateLog();
                packetsSinceLog = 0;
            } else if (sendCycle % 2 == 0) {
                json = m_cachedNetworkMetrics;
            } else {
                json = m_cachedDeviceStatus;
            }

            if (!sendData(json + "\n")) {
                std::cerr << "Send failed. Reconnecting...\n";
                break;
            }

            std::this_thread::sleep_for(
                std::chrono::milliseconds(kSendIntervalMs));
        }

        disconnect();
        if (m_running) {
            std::this_thread::sleep_for(
                std::chrono::milliseconds(kReconnectMs));
        }
    }
}

void DeviceClient::stop() {
    m_running = false;
    disconnect();
}

bool DeviceClient::connectToServer() {
    m_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_socket == INVALID_SOCKET) {
        std::cerr << "socket() failed: " << WSAGetLastError() << "\n";
        return false;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(kPort);
    inet_pton(AF_INET, kHost, &addr.sin_addr);

    if (connect(m_socket, reinterpret_cast<sockaddr*>(&addr),
                sizeof(addr)) == SOCKET_ERROR) {
        closesocket(m_socket);
        m_socket = INVALID_SOCKET;
        return false;
    }

    return true;
}

void DeviceClient::disconnect() {
    if (m_socket != INVALID_SOCKET) {
        shutdown(m_socket, SD_BOTH);
        closesocket(m_socket);
        m_socket = INVALID_SOCKET;
    }
    m_recvBuffer.clear();
}

bool DeviceClient::sendData(const std::string& data) {
    int total = 0;
    int len = static_cast<int>(data.size());
    while (total < len) {
        int sent = send(m_socket, data.c_str() + total, len - total, 0);
        if (sent == SOCKET_ERROR) return false;
        total += sent;
    }
    return true;
}

std::string DeviceClient::receiveLineBlocking() {
    while (true) {
        auto nl = m_recvBuffer.find('\n');
        if (nl != std::string::npos) {
            std::string line = m_recvBuffer.substr(0, nl);
            m_recvBuffer.erase(0, nl + 1);
            return line;
        }

        char buf[1024];
        int n = recv(m_socket, buf, sizeof(buf), 0);
        if (n <= 0) return "";
        m_recvBuffer.append(buf, n);
    }
}

bool DeviceClient::checkForServerCommand() {
    u_long available = 0;
    if (ioctlsocket(m_socket, FIONREAD, &available) == SOCKET_ERROR) {
        return false;
    }

    if (available == 0) {
        // Probe the connection: non-blocking peek detects server-side close.
        u_long nonBlock = 1;
        ioctlsocket(m_socket, FIONBIO, &nonBlock);

        char probe;
        int r = recv(m_socket, &probe, 1, MSG_PEEK);
        int err = WSAGetLastError();

        u_long block = 0;
        ioctlsocket(m_socket, FIONBIO, &block);

        if (r == 0) return false;
        if (r < 0 && err != WSAEWOULDBLOCK) return false;
        return true;
    }

    char buf[1024];
    int n = recv(m_socket, buf, sizeof(buf), 0);
    if (n <= 0) return false;
    m_recvBuffer.append(buf, n);

    while (true) {
        auto nl = m_recvBuffer.find('\n');
        if (nl == std::string::npos) break;

        std::string line = m_recvBuffer.substr(0, nl);
        m_recvBuffer.erase(0, nl + 1);

        std::string type = json_get_string(line, "type");
        if (type == "StopCommand") {
            std::cout << "Received StopCommand. Pausing...\n";
            m_started = false;
        } else if (type == "StartCommand") {
            std::cout << "Received StartCommand. Resuming...\n";
            m_started = true;
        }
    }
    return true;
}

bool DeviceClient::waitForHandshake() {
    std::string ack = receiveLineBlocking();
    if (ack.empty()) return false;

    std::string type = json_get_string(ack, "type");
    if (type != "ConnectionAck") {
        std::cerr << "Expected ConnectionAck, got: " << ack << "\n";
        return false;
    }
    int clientId = json_get_int(ack, "clientId");
    std::cout << "Received ConnectionAck, clientId=" << clientId << "\n";
    return true;
}

void DeviceClient::regenerateMetrics() {
    m_cachedNetworkMetrics = JsonBuilder()
        .add("type", "NetworkMetrics")
        .add("bandwidth", randomDouble(10.0, 1000.0))
        .add("latency", randomDouble(0.5, 150.0))
        .add("packet_loss", randomDouble(0.0, 5.0))
        .build();

    m_cachedDeviceStatus = JsonBuilder()
        .add("type", "DeviceStatus")
        .add("uptime",       randomInt(60, 360000))
        .add("cpu_usage",    randomInt(0, 100))
        .add("memory_usage", randomInt(10, 95))
        .build();
}

std::string DeviceClient::generateLog() {
    struct LogEntry {
        const char* message;
        const char* severity;
    };

    static const LogEntry errorLogs[] = {
        {"Kernel panic: unable to mount root filesystem",           "ERROR"},
        {"Critical firmware corruption detected, reboot required",  "ERROR"},
        {"Hardware failure on NIC port 2, link down",               "ERROR"},
        {"Unrecoverable memory ECC error in module DIMM_A1",        "ERROR"},
        {"Power supply unit 1 failed, running on backup PSU",       "ERROR"},
    };

    static const LogEntry warningLogs[] = {
        {"Temperature threshold exceeded on CPU sensor",            "WARNING"},
        {"Packet buffer overflow detected, dropping frames",        "WARNING"},
        {"DNS resolution timeout for upstream server 8.8.8.8",      "WARNING"},
        {"High CPU utilization detected (>90%) for 5 minutes",      "WARNING"},
        {"Disk usage on /var/log reached 85%",                      "WARNING"},
        {"SSL certificate expires in 7 days",                       "WARNING"},
    };

    static const LogEntry infoLogs[] = {
        {"Interface eth0 link state changed to UP",                 "INFO"},
        {"DHCP lease renewed successfully on eth0",                 "INFO"},
        {"NTP time synchronized with pool.ntp.org",                 "INFO"},
        {"Firmware update v2.4.1 available for download",           "INFO"},
        {"Connection to gateway 192.168.1.1 restored",             "INFO"},
        {"Spanning tree topology change detected on port 3",        "INFO"},
        {"New ARP entry added: 192.168.1.50 -> aa:bb:cc:dd:ee:ff", "INFO"},
        {"Routing table updated, default route via 10.0.0.1",       "INFO"},
    };

    static const LogEntry debugLogs[] = {
        {"Heartbeat packet sent to monitoring server",              "DEBUG"},
        {"Polling interface statistics, rx=1024 tx=512",            "DEBUG"},
        {"Cache hit ratio: 94.2%",                                  "DEBUG"},
        {"Worker thread pool utilization: 3/8 active",              "DEBUG"},
        {"Keepalive probe sent on TCP connection #47",              "DEBUG"},
    };

    int roll = randomInt(1, 100);
    const LogEntry* entry;

    if (roll <= 5) {
        entry = &errorLogs[randomInt(0, 4)];
    } else if (roll <= 20) {
        entry = &warningLogs[randomInt(0, 5)];
    } else if (roll <= 60) {
        entry = &infoLogs[randomInt(0, 7)];
    } else {
        entry = &debugLogs[randomInt(0, 4)];
    }

    if (std::string(entry->severity) == "WARNING" ||
        std::string(entry->severity) == "ERROR") {
        std::cerr << "[" << entry->severity << "] " << entry->message << "\n";
    }

    return JsonBuilder()
        .add("type", "Log")
        .add("message", entry->message)
        .add("severity", entry->severity)
        .build();
}
