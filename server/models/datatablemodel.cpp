#include "datatablemodel.h"

DataTableModel::DataTableModel(QObject* parent)
    : QAbstractTableModel(parent) {}

int DataTableModel::rowCount(const QModelIndex& parent) const {
    if (parent.isValid()) return 0;
    return m_states.size();
}

int DataTableModel::columnCount(const QModelIndex& parent) const {
    if (parent.isValid()) return 0;
    return 8;
}

QVariant DataTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= m_states.size()) {
        return {};
    }

    const auto& s = m_states.at(index.row());

    switch (role) {
    case ClientIdRole:    return s.clientId;
    case BandwidthRole:   return QString::number(s.bandwidth, 'f', 1);
    case LatencyRole:     return QString::number(s.latency, 'f', 1);
    case PacketLossRole:  return QString::number(s.packetLoss, 'f', 2);
    case UptimeRole:      return s.uptime;
    case CpuUsageRole:    return s.cpuUsage;
    case MemoryUsageRole: return s.memoryUsage;
    case LastUpdateRole:  return s.lastUpdate.toString("hh:mm:ss");
    default:              return {};
    }
}

QHash<int, QByteArray> DataTableModel::roleNames() const {
    return {
        {ClientIdRole,    "clientId"},
        {BandwidthRole,   "bandwidth"},
        {LatencyRole,     "latency"},
        {PacketLossRole,  "packetLoss"},
        {UptimeRole,      "uptime"},
        {CpuUsageRole,    "cpuUsage"},
        {MemoryUsageRole, "memoryUsage"},
        {LastUpdateRole,  "lastUpdate"}
    };
}

int DataTableModel::findRow(int clientId) const {
    for (int i = 0; i < m_states.size(); ++i) {
        if (m_states.at(i).clientId == clientId) return i;
    }
    return -1;
}

void DataTableModel::addClient(int clientId) {
    if (findRow(clientId) >= 0) return;

    int row = m_states.size();
    beginInsertRows(QModelIndex(), row, row);
    ClientState state;
    state.clientId = clientId;
    m_states.append(state);
    endInsertRows();
}

void DataTableModel::addPacket(const DataPacket& packet) {
    int row = findRow(packet.clientId);

    if (row < 0) {
        // New client — insert a row.
        row = m_states.size();
        beginInsertRows(QModelIndex(), row, row);
        ClientState state;
        state.clientId = packet.clientId;
        m_states.append(state);
        endInsertRows();
    }

    auto& s = m_states[row];
    s.lastUpdate = packet.timestamp;

    if (packet.type == "NetworkMetrics") {
        s.bandwidth = packet.bandwidth;
        s.latency = packet.latency;
        s.packetLoss = packet.packetLoss;
    } else if (packet.type == "DeviceStatus") {
        s.uptime = packet.uptime;
        s.cpuUsage = packet.cpuUsage;
        s.memoryUsage = packet.memoryUsage;
    }

    emit dataChanged(index(row, 0), index(row, columnCount() - 1));
}

void DataTableModel::removeClient(int clientId) {
    int row = findRow(clientId);
    if (row < 0) return;
    beginRemoveRows(QModelIndex(), row, row);
    m_states.removeAt(row);
    endRemoveRows();
}

void DataTableModel::clear() {
    beginResetModel();
    m_states.clear();
    endResetModel();
}
