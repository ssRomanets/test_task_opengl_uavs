/****************************************************************************
** Meta object code from reading C++ file 'structUavsWidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../UavsTestTask/structUavsWidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'structUavsWidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_structUavsWidget_t {
    QByteArrayData data[18];
    char stringdata0[353];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_structUavsWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_structUavsWidget_t qt_meta_stringdata_structUavsWidget = {
    {
QT_MOC_LITERAL(0, 0, 16), // "structUavsWidget"
QT_MOC_LITERAL(1, 17, 29), // "signalSetupUavsHgtCurrentName"
QT_MOC_LITERAL(2, 47, 0), // ""
QT_MOC_LITERAL(3, 48, 24), // "std::vector<std::string>"
QT_MOC_LITERAL(4, 73, 15), // "uavsNamesVector"
QT_MOC_LITERAL(5, 89, 32), // "slotFinalSamplingInputDataThread"
QT_MOC_LITERAL(6, 122, 18), // "uavsHgtNamesVector"
QT_MOC_LITERAL(7, 141, 29), // "slotDefinedUavsAreaVisibility"
QT_MOC_LITERAL(8, 171, 25), // "slotFixAreaUavsVisibility"
QT_MOC_LITERAL(9, 197, 24), // "slotEraseUavsInfoDataMap"
QT_MOC_LITERAL(10, 222, 11), // "std::string"
QT_MOC_LITERAL(11, 234, 11), // "uavsHgtName"
QT_MOC_LITERAL(12, 246, 20), // "setRadVisibleUavsLat"
QT_MOC_LITERAL(13, 267, 5), // "value"
QT_MOC_LITERAL(14, 273, 20), // "setRadVisibleUavsLon"
QT_MOC_LITERAL(15, 294, 18), // "setAntennaPointLat"
QT_MOC_LITERAL(16, 313, 18), // "setAntennaPointLon"
QT_MOC_LITERAL(17, 332, 20) // "setUavsAntennaHeight"

    },
    "structUavsWidget\0signalSetupUavsHgtCurrentName\0"
    "\0std::vector<std::string>\0uavsNamesVector\0"
    "slotFinalSamplingInputDataThread\0"
    "uavsHgtNamesVector\0slotDefinedUavsAreaVisibility\0"
    "slotFixAreaUavsVisibility\0"
    "slotEraseUavsInfoDataMap\0std::string\0"
    "uavsHgtName\0setRadVisibleUavsLat\0value\0"
    "setRadVisibleUavsLon\0setAntennaPointLat\0"
    "setAntennaPointLon\0setUavsAntennaHeight"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_structUavsWidget[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   64,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    1,   67,    2, 0x0a /* Public */,
       7,    0,   70,    2, 0x0a /* Public */,
       8,    0,   71,    2, 0x0a /* Public */,
       9,    1,   72,    2, 0x0a /* Public */,
      12,    1,   75,    2, 0x0a /* Public */,
      14,    1,   78,    2, 0x0a /* Public */,
      15,    1,   81,    2, 0x0a /* Public */,
      16,    1,   84,    2, 0x0a /* Public */,
      17,    1,   87,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 3,    6,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 10,   11,
    QMetaType::Void, QMetaType::Int,   13,
    QMetaType::Void, QMetaType::Int,   13,
    QMetaType::Void, QMetaType::Int,   13,
    QMetaType::Void, QMetaType::Int,   13,
    QMetaType::Void, QMetaType::Int,   13,

       0        // eod
};

void structUavsWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        structUavsWidget *_t = static_cast<structUavsWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->signalSetupUavsHgtCurrentName((*reinterpret_cast< const std::vector<std::string>(*)>(_a[1]))); break;
        case 1: _t->slotFinalSamplingInputDataThread((*reinterpret_cast< const std::vector<std::string>(*)>(_a[1]))); break;
        case 2: _t->slotDefinedUavsAreaVisibility(); break;
        case 3: _t->slotFixAreaUavsVisibility(); break;
        case 4: _t->slotEraseUavsInfoDataMap((*reinterpret_cast< const std::string(*)>(_a[1]))); break;
        case 5: _t->setRadVisibleUavsLat((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 6: _t->setRadVisibleUavsLon((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 7: _t->setAntennaPointLat((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 8: _t->setAntennaPointLon((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 9: _t->setUavsAntennaHeight((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (structUavsWidget::*_t)(const std::vector<std::string> & );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&structUavsWidget::signalSetupUavsHgtCurrentName)) {
                *result = 0;
                return;
            }
        }
    }
}

const QMetaObject structUavsWidget::staticMetaObject = {
    { &QWidget::staticMetaObject, qt_meta_stringdata_structUavsWidget.data,
      qt_meta_data_structUavsWidget,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *structUavsWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *structUavsWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_structUavsWidget.stringdata0))
        return static_cast<void*>(const_cast< structUavsWidget*>(this));
    return QWidget::qt_metacast(_clname);
}

int structUavsWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
void structUavsWidget::signalSetupUavsHgtCurrentName(const std::vector<std::string> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
