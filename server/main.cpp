#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "types/clientinfo.h"
#include "types/datapacket.h"

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);

    qRegisterMetaType<ClientInfo>("ClientInfo");
    qRegisterMetaType<DataPacket>("DataPacket");

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed,
        &app, []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("ColibriSocket", "Main");

    return QCoreApplication::exec();
}
