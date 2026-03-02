#include "clienttablemodel.h"

ClientTableModel::ClientTableModel(QObject* parent)
    : QAbstractTableModel(parent) {}

int ClientTableModel::rowCount(const QModelIndex& parent) const {
    if (parent.isValid()) return 0;
    return m_clients.size();
}

int ClientTableModel::columnCount(const QModelIndex& parent) const {
    if (parent.isValid()) return 0;
    return 5;
}

QVariant ClientTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= m_clients.size()) {
        return {};
    }

    const auto& client = m_clients.at(index.row());

    switch (role) {
    case ClientIdRole:    return client.id;
    case IpAddressRole:   return client.ip;
    case PortRole:        return client.port;
    case StatusRole:      return client.status;
    case MonitoringRole:  return client.monitoring;
    default:              return {};
    }
}

QHash<int, QByteArray> ClientTableModel::roleNames() const {
    return {
        {ClientIdRole,   "clientId"},
        {IpAddressRole,  "ipAddress"},
        {PortRole,       "port"},
        {StatusRole,     "status"},
        {MonitoringRole, "monitoring"}
    };
}

int ClientTableModel::clientIdAtRow(int row) const {
    if (row < 0 || row >= m_clients.size()) return -1;
    return m_clients.at(row).id;
}

void ClientTableModel::addClient(const ClientInfo& info) {
    beginInsertRows(QModelIndex(), m_clients.size(), m_clients.size());
    m_clients.append(info);
    endInsertRows();
}

void ClientTableModel::removeClient(int clientId) {
    for (int i = 0; i < m_clients.size(); ++i) {
        if (m_clients.at(i).id == clientId) {
            beginRemoveRows(QModelIndex(), i, i);
            m_clients.removeAt(i);
            endRemoveRows();
            return;
        }
    }
}

void ClientTableModel::updateClientStatus(int clientId,
                                           const QString& status) {
    for (int i = 0; i < m_clients.size(); ++i) {
        if (m_clients.at(i).id == clientId) {
            m_clients[i].status = status;
            emit dataChanged(index(i, 0), index(i, columnCount() - 1));
            return;
        }
    }
}

void ClientTableModel::setMonitoring(int clientId, bool enabled) {
    for (int i = 0; i < m_clients.size(); ++i) {
        if (m_clients.at(i).id == clientId) {
            m_clients[i].monitoring = enabled;
            emit dataChanged(index(i, 0), index(i, columnCount() - 1));
            return;
        }
    }
}

void ClientTableModel::clear() {
    beginResetModel();
    m_clients.clear();
    endResetModel();
}
