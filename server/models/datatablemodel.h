#ifndef DATATABLEMODEL_H
#define DATATABLEMODEL_H

#include <QAbstractTableModel>
#include <QVector>

#include "../types/datapacket.h"

// One row per client — shows the latest metrics and device status.
class DataTableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    enum Roles {
        ClientIdRole = Qt::UserRole + 1,
        BandwidthRole,
        LatencyRole,
        PacketLossRole,
        UptimeRole,
        CpuUsageRole,
        MemoryUsageRole,
        LastUpdateRole
    };

    explicit DataTableModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index,
                  int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

public slots:
    void addClient(int clientId);
    void addPacket(const DataPacket& packet);
    void removeClient(int clientId);
    void clear();

private:
    struct ClientState {
        int clientId = 0;
        double bandwidth = 0.0;
        double latency = 0.0;
        double packetLoss = 0.0;
        int uptime = 0;
        int cpuUsage = 0;
        int memoryUsage = 0;
        QDateTime lastUpdate;
    };

    int findRow(int clientId) const;

    QVector<ClientState> m_states;
};

#endif // DATATABLEMODEL_H
