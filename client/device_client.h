#ifndef DEVICE_CLIENT_H
#define DEVICE_CLIENT_H

#include <winsock2.h>
#include <ws2tcpip.h>

#include <atomic>
#include <string>
#include <thread>

class DeviceClient {
public:
    DeviceClient();
    ~DeviceClient();

    void run();
    void stop();

private:
    bool connectToServer();
    void disconnect();
    bool sendData(const std::string& data);
    std::string receiveLineBlocking();
    bool checkForServerCommand();
    bool waitForHandshake();

    void regenerateMetrics();
    std::string generateLog();

    static constexpr const char* kHost = "127.0.0.1";
    static constexpr int kPort = 12345;
    static constexpr int kReconnectMs = 5000;
    static constexpr int kSendIntervalMs = 500;
    static constexpr int kMetricsRefreshMs = 5000;

    SOCKET m_socket = INVALID_SOCKET;
    std::atomic<bool> m_running{false};
    std::atomic<bool> m_started{false};
    std::string m_recvBuffer;

    std::string m_cachedNetworkMetrics;
    std::string m_cachedDeviceStatus;
};

#endif // DEVICE_CLIENT_H
