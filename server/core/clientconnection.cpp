#include "clientconnection.h"

#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonParseError>

ClientConnection::ClientConnection(QTcpSocket* socket, int clientId,
                                   QObject* parent)
    : QObject(parent), m_socket(socket), m_clientId(clientId) {
    m_socket->setParent(this);

    connect(m_socket, &QTcpSocket::readyRead,
            this, &ClientConnection::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected,
            this, &ClientConnection::onDisconnected);
}

int ClientConnection::clientId() const {
    return m_clientId;
}

void ClientConnection::setClientId(int id) {
    m_clientId = id;
}

QString ClientConnection::peerAddress() const {
    if (!m_socket) return {};
    QHostAddress addr = m_socket->peerAddress();
    bool ok = false;
    QHostAddress v4(addr.toIPv4Address(&ok));
    return ok ? v4.toString() : addr.toString();
}

quint16 ClientConnection::peerPort() const {
    return m_socket ? m_socket->peerPort() : 0;
}

void ClientConnection::sendJson(const QJsonObject& object) {
    if (!m_socket || m_socket->state() != QAbstractSocket::ConnectedState) {
        return;
    }
    QJsonDocument doc(object);
    QByteArray data = doc.toJson(QJsonDocument::Compact) + '\n';
    m_socket->write(data);
}

void ClientConnection::onReadyRead() {
    m_buffer.append(m_socket->readAll());

    // Messages are newline-delimited JSON.
    while (m_buffer.contains('\n')) {
        int nlPos = m_buffer.indexOf('\n');
        QByteArray line = m_buffer.left(nlPos).trimmed();
        m_buffer.remove(0, nlPos + 1);

        if (line.isEmpty()) continue;

        QJsonParseError err;
        QJsonDocument doc = QJsonDocument::fromJson(line, &err);

        if (err.error != QJsonParseError::NoError || !doc.isObject()) {
            qWarning("Client #%d: invalid JSON: %s",
                     m_clientId, qPrintable(err.errorString()));
            continue;
        }

        emit jsonReceived(m_clientId, doc.object());
    }
}

void ClientConnection::onDisconnected() {
    emit disconnected(m_clientId);
}
