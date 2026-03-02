#ifndef DATAPACKET_H
#define DATAPACKET_H

#include <QDateTime>
#include <QMetaType>
#include <QString>

struct DataPacket {
    int clientId = 0;
    QString type;
    QString content;
    QDateTime timestamp;

    // Parsed NetworkMetrics fields.
    double bandwidth = 0.0;
    double latency = 0.0;
    double packetLoss = 0.0;

    // Parsed DeviceStatus fields.
    int uptime = 0;
    int cpuUsage = 0;
    int memoryUsage = 0;
};

Q_DECLARE_METATYPE(DataPacket)

#endif // DATAPACKET_H
