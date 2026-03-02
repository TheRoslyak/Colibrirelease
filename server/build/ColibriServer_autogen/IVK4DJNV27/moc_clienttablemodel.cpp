/****************************************************************************
** Meta object code from reading C++ file 'clienttablemodel.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../models/clienttablemodel.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'clienttablemodel.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSClientTableModelENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSClientTableModelENDCLASS = QtMocHelpers::stringData(
    "ClientTableModel",
    "addClient",
    "",
    "ClientInfo",
    "info",
    "removeClient",
    "clientId",
    "updateClientStatus",
    "status",
    "setMonitoring",
    "enabled",
    "clear",
    "clientIdAtRow",
    "row"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSClientTableModelENDCLASS_t {
    uint offsetsAndSizes[28];
    char stringdata0[17];
    char stringdata1[10];
    char stringdata2[1];
    char stringdata3[11];
    char stringdata4[5];
    char stringdata5[13];
    char stringdata6[9];
    char stringdata7[19];
    char stringdata8[7];
    char stringdata9[14];
    char stringdata10[8];
    char stringdata11[6];
    char stringdata12[14];
    char stringdata13[4];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSClientTableModelENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSClientTableModelENDCLASS_t qt_meta_stringdata_CLASSClientTableModelENDCLASS = {
    {
        QT_MOC_LITERAL(0, 16),  // "ClientTableModel"
        QT_MOC_LITERAL(17, 9),  // "addClient"
        QT_MOC_LITERAL(27, 0),  // ""
        QT_MOC_LITERAL(28, 10),  // "ClientInfo"
        QT_MOC_LITERAL(39, 4),  // "info"
        QT_MOC_LITERAL(44, 12),  // "removeClient"
        QT_MOC_LITERAL(57, 8),  // "clientId"
        QT_MOC_LITERAL(66, 18),  // "updateClientStatus"
        QT_MOC_LITERAL(85, 6),  // "status"
        QT_MOC_LITERAL(92, 13),  // "setMonitoring"
        QT_MOC_LITERAL(106, 7),  // "enabled"
        QT_MOC_LITERAL(114, 5),  // "clear"
        QT_MOC_LITERAL(120, 13),  // "clientIdAtRow"
        QT_MOC_LITERAL(134, 3)   // "row"
    },
    "ClientTableModel",
    "addClient",
    "",
    "ClientInfo",
    "info",
    "removeClient",
    "clientId",
    "updateClientStatus",
    "status",
    "setMonitoring",
    "enabled",
    "clear",
    "clientIdAtRow",
    "row"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSClientTableModelENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   50,    2, 0x0a,    1 /* Public */,
       5,    1,   53,    2, 0x0a,    3 /* Public */,
       7,    2,   56,    2, 0x0a,    5 /* Public */,
       9,    2,   61,    2, 0x0a,    8 /* Public */,
      11,    0,   66,    2, 0x0a,   11 /* Public */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
      12,    1,   67,    2, 0x102,   12 /* Public | MethodIsConst  */,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, QMetaType::Int, QMetaType::QString,    6,    8,
    QMetaType::Void, QMetaType::Int, QMetaType::Bool,    6,   10,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Int, QMetaType::Int,   13,

       0        // eod
};

Q_CONSTINIT const QMetaObject ClientTableModel::staticMetaObject = { {
    QMetaObject::SuperData::link<QAbstractTableModel::staticMetaObject>(),
    qt_meta_stringdata_CLASSClientTableModelENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSClientTableModelENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSClientTableModelENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<ClientTableModel, std::true_type>,
        // method 'addClient'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const ClientInfo &, std::false_type>,
        // method 'removeClient'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'updateClientStatus'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'setMonitoring'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'clear'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'clientIdAtRow'
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>
    >,
    nullptr
} };

void ClientTableModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ClientTableModel *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->addClient((*reinterpret_cast< std::add_pointer_t<ClientInfo>>(_a[1]))); break;
        case 1: _t->removeClient((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 2: _t->updateClientStatus((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 3: _t->setMonitoring((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[2]))); break;
        case 4: _t->clear(); break;
        case 5: { int _r = _t->clientIdAtRow((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 0:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< ClientInfo >(); break;
            }
            break;
        }
    }
}

const QMetaObject *ClientTableModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ClientTableModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSClientTableModelENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QAbstractTableModel::qt_metacast(_clname);
}

int ClientTableModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QAbstractTableModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    }
    return _id;
}
QT_WARNING_POP
