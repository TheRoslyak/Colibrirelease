/****************************************************************************
** Meta object code from reading C++ file 'servercontroller.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../controller/servercontroller.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'servercontroller.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.5.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSServerControllerENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSServerControllerENDCLASS = QtMocHelpers::stringData(
    "ServerController",
    "QML.Element",
    "auto",
    "QML.Singleton",
    "true",
    "logTextChanged",
    "",
    "serverRunningChanged",
    "thresholdsChanged",
    "onLogMessage",
    "message",
    "onMonitoringChanged",
    "clientId",
    "enabled",
    "startServer",
    "stopServer",
    "enableMonitoring",
    "disableMonitoring",
    "clientModel",
    "ClientTableModel*",
    "dataModel",
    "DataTableModel*",
    "logText",
    "serverRunning",
    "cpuWarn",
    "cpuCrit",
    "memWarn",
    "memCrit",
    "latencyWarn",
    "latencyCrit",
    "pktLossWarn",
    "pktLossCrit"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSServerControllerENDCLASS_t {
    uint offsetsAndSizes[64];
    char stringdata0[17];
    char stringdata1[12];
    char stringdata2[5];
    char stringdata3[14];
    char stringdata4[5];
    char stringdata5[15];
    char stringdata6[1];
    char stringdata7[21];
    char stringdata8[18];
    char stringdata9[13];
    char stringdata10[8];
    char stringdata11[20];
    char stringdata12[9];
    char stringdata13[8];
    char stringdata14[12];
    char stringdata15[11];
    char stringdata16[17];
    char stringdata17[18];
    char stringdata18[12];
    char stringdata19[18];
    char stringdata20[10];
    char stringdata21[16];
    char stringdata22[8];
    char stringdata23[14];
    char stringdata24[8];
    char stringdata25[8];
    char stringdata26[8];
    char stringdata27[8];
    char stringdata28[12];
    char stringdata29[12];
    char stringdata30[12];
    char stringdata31[12];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSServerControllerENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSServerControllerENDCLASS_t qt_meta_stringdata_CLASSServerControllerENDCLASS = {
    {
        QT_MOC_LITERAL(0, 16),  // "ServerController"
        QT_MOC_LITERAL(17, 11),  // "QML.Element"
        QT_MOC_LITERAL(29, 4),  // "auto"
        QT_MOC_LITERAL(34, 13),  // "QML.Singleton"
        QT_MOC_LITERAL(48, 4),  // "true"
        QT_MOC_LITERAL(53, 14),  // "logTextChanged"
        QT_MOC_LITERAL(68, 0),  // ""
        QT_MOC_LITERAL(69, 20),  // "serverRunningChanged"
        QT_MOC_LITERAL(90, 17),  // "thresholdsChanged"
        QT_MOC_LITERAL(108, 12),  // "onLogMessage"
        QT_MOC_LITERAL(121, 7),  // "message"
        QT_MOC_LITERAL(129, 19),  // "onMonitoringChanged"
        QT_MOC_LITERAL(149, 8),  // "clientId"
        QT_MOC_LITERAL(158, 7),  // "enabled"
        QT_MOC_LITERAL(166, 11),  // "startServer"
        QT_MOC_LITERAL(178, 10),  // "stopServer"
        QT_MOC_LITERAL(189, 16),  // "enableMonitoring"
        QT_MOC_LITERAL(206, 17),  // "disableMonitoring"
        QT_MOC_LITERAL(224, 11),  // "clientModel"
        QT_MOC_LITERAL(236, 17),  // "ClientTableModel*"
        QT_MOC_LITERAL(254, 9),  // "dataModel"
        QT_MOC_LITERAL(264, 15),  // "DataTableModel*"
        QT_MOC_LITERAL(280, 7),  // "logText"
        QT_MOC_LITERAL(288, 13),  // "serverRunning"
        QT_MOC_LITERAL(302, 7),  // "cpuWarn"
        QT_MOC_LITERAL(310, 7),  // "cpuCrit"
        QT_MOC_LITERAL(318, 7),  // "memWarn"
        QT_MOC_LITERAL(326, 7),  // "memCrit"
        QT_MOC_LITERAL(334, 11),  // "latencyWarn"
        QT_MOC_LITERAL(346, 11),  // "latencyCrit"
        QT_MOC_LITERAL(358, 11),  // "pktLossWarn"
        QT_MOC_LITERAL(370, 11)   // "pktLossCrit"
    },
    "ServerController",
    "QML.Element",
    "auto",
    "QML.Singleton",
    "true",
    "logTextChanged",
    "",
    "serverRunningChanged",
    "thresholdsChanged",
    "onLogMessage",
    "message",
    "onMonitoringChanged",
    "clientId",
    "enabled",
    "startServer",
    "stopServer",
    "enableMonitoring",
    "disableMonitoring",
    "clientModel",
    "ClientTableModel*",
    "dataModel",
    "DataTableModel*",
    "logText",
    "serverRunning",
    "cpuWarn",
    "cpuCrit",
    "memWarn",
    "memCrit",
    "latencyWarn",
    "latencyCrit",
    "pktLossWarn",
    "pktLossCrit"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSServerControllerENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       2,   14, // classinfo
       9,   18, // methods
      12,   91, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // classinfo: key, value
       1,    2,
       3,    4,

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       5,    0,   72,    6, 0x06,   13 /* Public */,
       7,    0,   73,    6, 0x06,   14 /* Public */,
       8,    0,   74,    6, 0x06,   15 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       9,    1,   75,    6, 0x08,   16 /* Private */,
      11,    2,   78,    6, 0x08,   18 /* Private */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
      14,    0,   83,    6, 0x02,   21 /* Public */,
      15,    0,   84,    6, 0x02,   22 /* Public */,
      16,    1,   85,    6, 0x02,   23 /* Public */,
      17,    1,   88,    6, 0x02,   25 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::QString,   10,
    QMetaType::Void, QMetaType::Int, QMetaType::Bool,   12,   13,

 // methods: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   12,
    QMetaType::Void, QMetaType::Int,   12,

 // properties: name, type, flags
      18, 0x80000000 | 19, 0x00015409, uint(-1), 0,
      20, 0x80000000 | 21, 0x00015409, uint(-1), 0,
      22, QMetaType::QString, 0x00015001, uint(0), 0,
      23, QMetaType::Bool, 0x00015001, uint(1), 0,
      24, QMetaType::Int, 0x00015103, uint(2), 0,
      25, QMetaType::Int, 0x00015103, uint(2), 0,
      26, QMetaType::Int, 0x00015103, uint(2), 0,
      27, QMetaType::Int, 0x00015103, uint(2), 0,
      28, QMetaType::Int, 0x00015103, uint(2), 0,
      29, QMetaType::Int, 0x00015103, uint(2), 0,
      30, QMetaType::Int, 0x00015103, uint(2), 0,
      31, QMetaType::Int, 0x00015103, uint(2), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject ServerController::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSServerControllerENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSServerControllerENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_metaTypeArray<
        // property 'clientModel'
        ClientTableModel*,
        // property 'dataModel'
        DataTableModel*,
        // property 'logText'
        QString,
        // property 'serverRunning'
        bool,
        // property 'cpuWarn'
        int,
        // property 'cpuCrit'
        int,
        // property 'memWarn'
        int,
        // property 'memCrit'
        int,
        // property 'latencyWarn'
        int,
        // property 'latencyCrit'
        int,
        // property 'pktLossWarn'
        int,
        // property 'pktLossCrit'
        int,
        // Q_OBJECT / Q_GADGET
        ServerController,
        // method 'logTextChanged'
        void,
        // method 'serverRunningChanged'
        void,
        // method 'thresholdsChanged'
        void,
        // method 'onLogMessage'
        void,
        const QString &,
        // method 'onMonitoringChanged'
        void,
        int,
        bool,
        // method 'startServer'
        void,
        // method 'stopServer'
        void,
        // method 'enableMonitoring'
        void,
        int,
        // method 'disableMonitoring'
        void,
        int
    >,
    nullptr
} };

void ServerController::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ServerController *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->logTextChanged(); break;
        case 1: _t->serverRunningChanged(); break;
        case 2: _t->thresholdsChanged(); break;
        case 3: _t->onLogMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 4: _t->onMonitoringChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[2]))); break;
        case 5: _t->startServer(); break;
        case 6: _t->stopServer(); break;
        case 7: _t->enableMonitoring((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 8: _t->disableMonitoring((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ServerController::*)();
            if (_t _q_method = &ServerController::logTextChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ServerController::*)();
            if (_t _q_method = &ServerController::serverRunningChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (ServerController::*)();
            if (_t _q_method = &ServerController::thresholdsChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 0:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< ClientTableModel* >(); break;
        case 1:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< DataTableModel* >(); break;
        }
    } else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<ServerController *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< ClientTableModel**>(_v) = _t->clientModel(); break;
        case 1: *reinterpret_cast< DataTableModel**>(_v) = _t->dataModel(); break;
        case 2: *reinterpret_cast< QString*>(_v) = _t->logText(); break;
        case 3: *reinterpret_cast< bool*>(_v) = _t->serverRunning(); break;
        case 4: *reinterpret_cast< int*>(_v) = _t->cpuWarn(); break;
        case 5: *reinterpret_cast< int*>(_v) = _t->cpuCrit(); break;
        case 6: *reinterpret_cast< int*>(_v) = _t->memWarn(); break;
        case 7: *reinterpret_cast< int*>(_v) = _t->memCrit(); break;
        case 8: *reinterpret_cast< int*>(_v) = _t->latencyWarn(); break;
        case 9: *reinterpret_cast< int*>(_v) = _t->latencyCrit(); break;
        case 10: *reinterpret_cast< int*>(_v) = _t->pktLossWarn(); break;
        case 11: *reinterpret_cast< int*>(_v) = _t->pktLossCrit(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<ServerController *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 4: _t->setCpuWarn(*reinterpret_cast< int*>(_v)); break;
        case 5: _t->setCpuCrit(*reinterpret_cast< int*>(_v)); break;
        case 6: _t->setMemWarn(*reinterpret_cast< int*>(_v)); break;
        case 7: _t->setMemCrit(*reinterpret_cast< int*>(_v)); break;
        case 8: _t->setLatencyWarn(*reinterpret_cast< int*>(_v)); break;
        case 9: _t->setLatencyCrit(*reinterpret_cast< int*>(_v)); break;
        case 10: _t->setPktLossWarn(*reinterpret_cast< int*>(_v)); break;
        case 11: _t->setPktLossCrit(*reinterpret_cast< int*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
}

const QMetaObject *ServerController::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ServerController::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSServerControllerENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ServerController::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 9;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    }
    return _id;
}

// SIGNAL 0
void ServerController::logTextChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void ServerController::serverRunningChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void ServerController::thresholdsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
