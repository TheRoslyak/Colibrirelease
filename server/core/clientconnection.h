#ifndef CLIENTCONNECTION_H
#define CLIENTCONNECTION_H

#include <QByteArray>
#include <QJsonObject>
#include <QObject>
#include <QTcpSocket>

class ClientConnection : public QObject {
    Q_OBJECT

public:
    explicit ClientConnection(QTcpSocket* socket, int clientId,
                              QObject* parent = nullptr);

    int clientId() const;
    void setClientId(int id);
    QString peerAddress() const;
    quint16 peerPort() const;

    void sendJson(const QJsonObject& object);

signals:
    void jsonReceived(int clientId, const QJsonObject& object);
    void disconnected(int clientId);

private slots:
    void onReadyRead();
    void onDisconnected();

private:
    QTcpSocket* m_socket = nullptr;
    int m_clientId = 0;
    QByteArray m_buffer;
};

#endif // CLIENTCONNECTION_H
