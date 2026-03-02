#ifndef CLIENTTABLEMODEL_H
#define CLIENTTABLEMODEL_H

#include <QAbstractTableModel>
#include <QVector>

#include "../types/clientinfo.h"

class ClientTableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    enum Roles {
        ClientIdRole = Qt::UserRole + 1,
        IpAddressRole,
        PortRole,
        StatusRole,
        MonitoringRole
    };

    explicit ClientTableModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index,
                  int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE int clientIdAtRow(int row) const;

public slots:
    void addClient(const ClientInfo& info);
    void removeClient(int clientId);
    void updateClientStatus(int clientId, const QString& status);
    void setMonitoring(int clientId, bool enabled);
    void clear();

private:
    QVector<ClientInfo> m_clients;
};

#endif // CLIENTTABLEMODEL_H
