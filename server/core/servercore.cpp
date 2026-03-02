#include "servercore.h"

#include <QJsonDocument>
#include <QJsonObject>

#include "clientconnection.h"

static constexpr quint16 kListenPort = 12345;

ServerCore::ServerCore(QObject* parent) : QObject(parent) {}

ServerCore::~ServerCore() {
    stopServer();
}

void ServerCore::startServer() {
    if (m_tcpServer) {
        emit logMessage("Server is already running");
        return;
    }

    m_tcpServer = new QTcpServer(this);

    connect(m_tcpServer, &QTcpServer::newConnection,
            this, &ServerCore::onNewConnection);

    if (!m_tcpServer->listen(QHostAddress::Any, kListenPort)) {
        emit logMessage("Failed to start server: "
                        + m_tcpServer->errorString());
        delete m_tcpServer;
        m_tcpServer = nullptr;
        return;
    }

    emit logMessage(QString("Server listening on port %1").arg(kListenPort));
}

void ServerCore::stopServer() {
    if (!m_tcpServer) return;

    const auto clients = m_clients.values();
    for (auto* conn : clients) {
        conn->deleteLater();
    }
    m_clients.clear();

    m_tcpServer->close();
    delete m_tcpServer;
    m_tcpServer = nullptr;

    emit logMessage("Server stopped, all clients disconnected");
}

void ServerCore::enableMonitoring(int clientId) {
    auto* conn = m_clients.value(clientId, nullptr);
    if (!conn) return;

    QJsonObject cmd;
    cmd["type"] = "StartCommand";
    conn->sendJson(cmd);

    emit monitoringChanged(clientId, true);
    emit logMessage(QString("Monitoring enabled for client #%1").arg(clientId));
}

void ServerCore::disableMonitoring(int clientId) {
    auto* conn = m_clients.value(clientId, nullptr);
    if (!conn) return;

    QJsonObject cmd;
    cmd["type"] = "StopCommand";
    conn->sendJson(cmd);

    emit monitoringChanged(clientId, false);
    emit logMessage(QString("Monitoring disabled for client #%1").arg(clientId));
}

void ServerCore::onNewConnection() {
    while (m_tcpServer->hasPendingConnections()) {
        QTcpSocket* raw = m_tcpServer->nextPendingConnection();
        if (!raw) continue;

        int id = m_nextClientId++;
        auto* conn = new ClientConnection(raw, id, this);

        m_clients.insert(id, conn);

        connect(conn, &ClientConnection::jsonReceived,
                this, &ServerCore::onJsonReceived);
        connect(conn, &ClientConnection::disconnected,
                this, &ServerCore::onClientDisconnected);

        QJsonObject ack;
        ack["type"] = "ConnectionAck";
        ack["clientId"] = id;
        conn->sendJson(ack);

        ClientInfo info;
        info.id = id;
        info.ip = conn->peerAddress();
        info.port = conn->peerPort();
        info.status = "Connected";
        info.monitoring = false;

        emit clientConnected(info);
        emit logMessage(QString("Client #%1 connected from %2:%3")
                            .arg(id)
                            .arg(info.ip)
                            .arg(info.port));
    }
}

void ServerCore::onJsonReceived(int clientId, const QJsonObject& object) {
    QString type = object.value("type").toString();

    DataPacket packet;
    packet.clientId = clientId;
    packet.type = type;
    packet.timestamp = QDateTime::currentDateTime();

    QJsonDocument doc(object);
    packet.content = QString::fromUtf8(
        doc.toJson(QJsonDocument::Compact));

    if (type == "NetworkMetrics") {
        packet.bandwidth = object.value("bandwidth").toDouble();
        packet.latency = object.value("latency").toDouble();
        packet.packetLoss = object.value("packet_loss").toDouble();
    } else if (type == "DeviceStatus") {
        packet.uptime = object.value("uptime").toInt();
        packet.cpuUsage = object.value("cpu_usage").toInt();
        packet.memoryUsage = object.value("memory_usage").toInt();
    }

    emit dataReceived(packet);

    if (type == "Log") {
        QString severity = object.value("severity").toString();
        if (severity == "WARNING" || severity == "ERROR") {
            QString msg = object.value("message").toString();
            emit logMessage(QString("[%1] Client #%2: %3")
                                .arg(severity)
                                .arg(clientId)
                                .arg(msg));
        }
    }
}

void ServerCore::onClientDisconnected(int clientId) {
    if (auto* conn = m_clients.take(clientId)) {
        emit clientDisconnected(clientId);
        emit logMessage(QString("Client #%1 disconnected").arg(clientId));
        conn->deleteLater();
    }
}
