#ifndef SERVERCONTROLLER_H
#define SERVERCONTROLLER_H

#include <QObject>
#include <QQmlEngine>
#include <QThread>

#include "../core/servercore.h"
#include "../models/clienttablemodel.h"
#include "../models/datatablemodel.h"

class ServerController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(ClientTableModel* clientModel READ clientModel CONSTANT)
    Q_PROPERTY(DataTableModel* dataModel READ dataModel CONSTANT)
    Q_PROPERTY(QString logText READ logText NOTIFY logTextChanged)
    Q_PROPERTY(bool serverRunning READ serverRunning NOTIFY serverRunningChanged)

    Q_PROPERTY(int cpuWarn READ cpuWarn WRITE setCpuWarn NOTIFY thresholdsChanged)
    Q_PROPERTY(int cpuCrit READ cpuCrit WRITE setCpuCrit NOTIFY thresholdsChanged)
    Q_PROPERTY(int memWarn READ memWarn WRITE setMemWarn NOTIFY thresholdsChanged)
    Q_PROPERTY(int memCrit READ memCrit WRITE setMemCrit NOTIFY thresholdsChanged)
    Q_PROPERTY(int latencyWarn READ latencyWarn WRITE setLatencyWarn NOTIFY thresholdsChanged)
    Q_PROPERTY(int latencyCrit READ latencyCrit WRITE setLatencyCrit NOTIFY thresholdsChanged)
    Q_PROPERTY(int pktLossWarn READ pktLossWarn WRITE setPktLossWarn NOTIFY thresholdsChanged)
    Q_PROPERTY(int pktLossCrit READ pktLossCrit WRITE setPktLossCrit NOTIFY thresholdsChanged)

public:
    explicit ServerController(QObject* parent = nullptr);
    ~ServerController() override;

    ClientTableModel* clientModel();
    DataTableModel* dataModel();
    QString logText() const;
    bool serverRunning() const;

    int cpuWarn() const { return m_cpuWarn; }
    int cpuCrit() const { return m_cpuCrit; }
    int memWarn() const { return m_memWarn; }
    int memCrit() const { return m_memCrit; }
    int latencyWarn() const { return m_latencyWarn; }
    int latencyCrit() const { return m_latencyCrit; }
    int pktLossWarn() const { return m_pktLossWarn; }
    int pktLossCrit() const { return m_pktLossCrit; }

    void setCpuWarn(int v) { if (m_cpuWarn != v) { m_cpuWarn = v; emit thresholdsChanged(); } }
    void setCpuCrit(int v) { if (m_cpuCrit != v) { m_cpuCrit = v; emit thresholdsChanged(); } }
    void setMemWarn(int v) { if (m_memWarn != v) { m_memWarn = v; emit thresholdsChanged(); } }
    void setMemCrit(int v) { if (m_memCrit != v) { m_memCrit = v; emit thresholdsChanged(); } }
    void setLatencyWarn(int v) { if (m_latencyWarn != v) { m_latencyWarn = v; emit thresholdsChanged(); } }
    void setLatencyCrit(int v) { if (m_latencyCrit != v) { m_latencyCrit = v; emit thresholdsChanged(); } }
    void setPktLossWarn(int v) { if (m_pktLossWarn != v) { m_pktLossWarn = v; emit thresholdsChanged(); } }
    void setPktLossCrit(int v) { if (m_pktLossCrit != v) { m_pktLossCrit = v; emit thresholdsChanged(); } }

    Q_INVOKABLE void startServer();
    Q_INVOKABLE void stopServer();
    Q_INVOKABLE void enableMonitoring(int clientId);
    Q_INVOKABLE void disableMonitoring(int clientId);

signals:
    void logTextChanged();
    void serverRunningChanged();
    void thresholdsChanged();

private slots:
    void onLogMessage(const QString& message);
    void onMonitoringChanged(int clientId, bool enabled);

private:
    QThread m_workerThread;
    ServerCore* m_serverCore = nullptr;
    ClientTableModel* m_clientModel = nullptr;
    DataTableModel* m_dataModel = nullptr;
    QString m_logText;
    bool m_serverRunning = false;

    int m_cpuWarn = 70;
    int m_cpuCrit = 90;
    int m_memWarn = 70;
    int m_memCrit = 90;
    int m_latencyWarn = 100;
    int m_latencyCrit = 200;
    int m_pktLossWarn = 2;
    int m_pktLossCrit = 5;
};

#endif // SERVERCONTROLLER_H
