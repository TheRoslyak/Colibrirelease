#include "servercontroller.h"

#include <QMetaObject>

ServerController::ServerController(QObject* parent)
    : QObject(parent) {
    qRegisterMetaType<ClientInfo>("ClientInfo");
    qRegisterMetaType<DataPacket>("DataPacket");

    m_clientModel = new ClientTableModel(this);
    m_dataModel = new DataTableModel(this);

    m_serverCore = new ServerCore();
    m_serverCore->moveToThread(&m_workerThread);

    connect(&m_workerThread, &QThread::finished,
            m_serverCore, &QObject::deleteLater);

    connect(m_serverCore, &ServerCore::clientConnected,
            m_clientModel, &ClientTableModel::addClient);
    connect(m_serverCore, &ServerCore::clientConnected, this,
            [this](const ClientInfo& info) {
                m_dataModel->addClient(info.id);
            });
    connect(m_serverCore, &ServerCore::clientDisconnected,
            m_clientModel, &ClientTableModel::removeClient);
    connect(m_serverCore, &ServerCore::clientDisconnected,
            m_dataModel, &DataTableModel::removeClient);
    connect(m_serverCore, &ServerCore::dataReceived,
            m_dataModel, &DataTableModel::addPacket);
    connect(m_serverCore, &ServerCore::monitoringChanged,
            this, &ServerController::onMonitoringChanged);
    connect(m_serverCore, &ServerCore::logMessage,
            this, &ServerController::onLogMessage);

    m_workerThread.start();
}

ServerController::~ServerController() {
    if (m_serverRunning) {
        QMetaObject::invokeMethod(m_serverCore, &ServerCore::stopServer,
                                  Qt::BlockingQueuedConnection);
    }
    m_workerThread.quit();
    m_workerThread.wait();
}

ClientTableModel* ServerController::clientModel() {
    return m_clientModel;
}

DataTableModel* ServerController::dataModel() {
    return m_dataModel;
}

QString ServerController::logText() const {
    return m_logText;
}

bool ServerController::serverRunning() const {
    return m_serverRunning;
}

void ServerController::startServer() {
    QMetaObject::invokeMethod(m_serverCore, &ServerCore::startServer);
    m_serverRunning = true;
    emit serverRunningChanged();
    onLogMessage("Server started");
}

void ServerController::stopServer() {
    QMetaObject::invokeMethod(m_serverCore, &ServerCore::stopServer);
    m_clientModel->clear();
    m_dataModel->clear();
    m_serverRunning = false;
    emit serverRunningChanged();
    onLogMessage("Server stopped");
}

void ServerController::enableMonitoring(int clientId) {
    QMetaObject::invokeMethod(m_serverCore, "enableMonitoring",
                              Q_ARG(int, clientId));
}

void ServerController::disableMonitoring(int clientId) {
    QMetaObject::invokeMethod(m_serverCore, "disableMonitoring",
                              Q_ARG(int, clientId));
}

void ServerController::onMonitoringChanged(int clientId, bool enabled) {
    m_clientModel->setMonitoring(clientId, enabled);
}

void ServerController::onLogMessage(const QString& message) {
    m_logText.prepend(QDateTime::currentDateTime().toString("[hh:mm:ss] ")
                      + message + "\n");
    emit logTextChanged();
}
