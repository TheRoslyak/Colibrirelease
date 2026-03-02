#ifndef SERVERCORE_H
#define SERVERCORE_H

#include <QMap>
#include <QObject>
#include <QTcpServer>

#include "../types/clientinfo.h"
#include "../types/datapacket.h"

class ClientConnection;

class ServerCore : public QObject {
    Q_OBJECT

public:
    explicit ServerCore(QObject* parent = nullptr);
    ~ServerCore() override;

public slots:
    void startServer();
    void stopServer();
    void enableMonitoring(int clientId);
    void disableMonitoring(int clientId);

signals:
    void clientConnected(const ClientInfo& info);
    void clientDisconnected(int clientId);
    void dataReceived(const DataPacket& packet);
    void monitoringChanged(int clientId, bool enabled);
    void logMessage(const QString& message);

private slots:
    void onNewConnection();
    void onJsonReceived(int clientId, const QJsonObject& object);
    void onClientDisconnected(int clientId);

private:
    QTcpServer* m_tcpServer = nullptr;
    QMap<int, ClientConnection*> m_clients;
    int m_nextClientId = 1;
};

#endif // SERVERCORE_H
