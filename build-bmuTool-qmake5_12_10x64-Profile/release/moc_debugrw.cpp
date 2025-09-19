/****************************************************************************
** Meta object code from reading C++ file 'debugrw.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.10)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../bmuTool/views/debugrw.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'debugrw.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.10. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_DebugRW_t {
    QByteArrayData data[12];
    char stringdata0[152];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DebugRW_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DebugRW_t qt_meta_stringdata_DebugRW = {
    {
QT_MOC_LITERAL(0, 0, 7), // "DebugRW"
QT_MOC_LITERAL(1, 8, 7), // "cmdSend"
QT_MOC_LITERAL(2, 16, 0), // ""
QT_MOC_LITERAL(3, 17, 1), // "b"
QT_MOC_LITERAL(4, 19, 7), // "uint8_t"
QT_MOC_LITERAL(5, 27, 7), // "msgType"
QT_MOC_LITERAL(6, 35, 26), // "on_chk_wBytes_stateChanged"
QT_MOC_LITERAL(7, 62, 4), // "arg1"
QT_MOC_LITERAL(8, 67, 25), // "on_chk_wBits_stateChanged"
QT_MOC_LITERAL(9, 93, 18), // "on_pb_read_clicked"
QT_MOC_LITERAL(10, 112, 19), // "on_pb_write_clicked"
QT_MOC_LITERAL(11, 132, 19) // "on_pb_clear_clicked"

    },
    "DebugRW\0cmdSend\0\0b\0uint8_t\0msgType\0"
    "on_chk_wBytes_stateChanged\0arg1\0"
    "on_chk_wBits_stateChanged\0on_pb_read_clicked\0"
    "on_pb_write_clicked\0on_pb_clear_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DebugRW[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,   44,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       6,    1,   49,    2, 0x08 /* Private */,
       8,    1,   52,    2, 0x08 /* Private */,
       9,    0,   55,    2, 0x08 /* Private */,
      10,    0,   56,    2, 0x08 /* Private */,
      11,    0,   57,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::QByteArray, 0x80000000 | 4,    3,    5,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void DebugRW::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DebugRW *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->cmdSend((*reinterpret_cast< QByteArray(*)>(_a[1])),(*reinterpret_cast< uint8_t(*)>(_a[2]))); break;
        case 1: _t->on_chk_wBytes_stateChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 2: _t->on_chk_wBits_stateChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->on_pb_read_clicked(); break;
        case 4: _t->on_pb_write_clicked(); break;
        case 5: _t->on_pb_clear_clicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (DebugRW::*)(QByteArray , uint8_t );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DebugRW::cmdSend)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject DebugRW::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_DebugRW.data,
    qt_meta_data_DebugRW,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *DebugRW::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DebugRW::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DebugRW.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int DebugRW::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 6;
    }
    return _id;
}

// SIGNAL 0
void DebugRW::cmdSend(QByteArray _t1, uint8_t _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
