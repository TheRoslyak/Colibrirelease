#ifndef CLIENTINFO_H
#define CLIENTINFO_H

#include <QMetaType>
#include <QString>

struct ClientInfo {
    int id = 0;
    QString ip;
    quint16 port = 0;
    QString status;
    bool monitoring = false;
};

Q_DECLARE_METATYPE(ClientInfo)

#endif // CLIENTINFO_H
