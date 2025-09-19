/****************************************************************************
** Meta object code from reading C++ file 'frmbalancebox_WM.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.10)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../bmuTool/views/frmbalancebox_WM/frmbalancebox_WM.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'frmbalancebox_WM.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.10. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_frmBalanceBox_WM_t {
    QByteArrayData data[18];
    char stringdata0[307];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_frmBalanceBox_WM_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_frmBalanceBox_WM_t qt_meta_stringdata_frmBalanceBox_WM = {
    {
QT_MOC_LITERAL(0, 0, 16), // "frmBalanceBox_WM"
QT_MOC_LITERAL(1, 17, 11), // "valueChange"
QT_MOC_LITERAL(2, 29, 0), // ""
QT_MOC_LITERAL(3, 30, 1), // "b"
QT_MOC_LITERAL(4, 32, 22), // "on_btnManually_clicked"
QT_MOC_LITERAL(5, 55, 19), // "on_btnForce_clicked"
QT_MOC_LITERAL(6, 75, 18), // "on_btnMode_clicked"
QT_MOC_LITERAL(7, 94, 18), // "on_btnAuto_clicked"
QT_MOC_LITERAL(8, 113, 27), // "on_btnManually_loop_clicked"
QT_MOC_LITERAL(9, 141, 11), // "timerUpdate"
QT_MOC_LITERAL(10, 153, 36), // "on_btnManually_AlternateLoop_..."
QT_MOC_LITERAL(11, 190, 22), // "cb_AllCheckStateChange"
QT_MOC_LITERAL(12, 213, 15), // "ScriptpBClicked"
QT_MOC_LITERAL(13, 229, 14), // "ScriptTimerOut"
QT_MOC_LITERAL(14, 244, 24), // "sPinBox_valueChangedSlot"
QT_MOC_LITERAL(15, 269, 27), // "on_chk_keepTop_stateChanged"
QT_MOC_LITERAL(16, 297, 4), // "arg1"
QT_MOC_LITERAL(17, 302, 4) // "open"

    },
    "frmBalanceBox_WM\0valueChange\0\0b\0"
    "on_btnManually_clicked\0on_btnForce_clicked\0"
    "on_btnMode_clicked\0on_btnAuto_clicked\0"
    "on_btnManually_loop_clicked\0timerUpdate\0"
    "on_btnManually_AlternateLoop_clicked\0"
    "cb_AllCheckStateChange\0ScriptpBClicked\0"
    "ScriptTimerOut\0sPinBox_valueChangedSlot\0"
    "on_chk_keepTop_stateChanged\0arg1\0open"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_frmBalanceBox_WM[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      14,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   84,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       4,    0,   87,    2, 0x08 /* Private */,
       5,    0,   88,    2, 0x08 /* Private */,
       6,    0,   89,    2, 0x08 /* Private */,
       7,    0,   90,    2, 0x08 /* Private */,
       8,    0,   91,    2, 0x08 /* Private */,
       9,    0,   92,    2, 0x08 /* Private */,
      10,    0,   93,    2, 0x08 /* Private */,
      11,    0,   94,    2, 0x08 /* Private */,
      12,    0,   95,    2, 0x08 /* Private */,
      13,    0,   96,    2, 0x08 /* Private */,
      14,    0,   97,    2, 0x08 /* Private */,
      15,    1,   98,    2, 0x08 /* Private */,
      17,    0,  101,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QByteArray,    3,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   16,
    QMetaType::Void,

       0        // eod
};

void frmBalanceBox_WM::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<frmBalanceBox_WM *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->valueChange((*reinterpret_cast< QByteArray(*)>(_a[1]))); break;
        case 1: _t->on_btnManually_clicked(); break;
        case 2: _t->on_btnForce_clicked(); break;
        case 3: _t->on_btnMode_clicked(); break;
        case 4: _t->on_btnAuto_clicked(); break;
        case 5: _t->on_btnManually_loop_clicked(); break;
        case 6: _t->timerUpdate(); break;
        case 7: _t->on_btnManually_AlternateLoop_clicked(); break;
        case 8: _t->cb_AllCheckStateChange(); break;
        case 9: _t->ScriptpBClicked(); break;
        case 10: _t->ScriptTimerOut(); break;
        case 11: _t->sPinBox_valueChangedSlot(); break;
        case 12: _t->on_chk_keepTop_stateChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 13: _t->open(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (frmBalanceBox_WM::*)(QByteArray );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&frmBalanceBox_WM::valueChange)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject frmBalanceBox_WM::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_frmBalanceBox_WM.data,
    qt_meta_data_frmBalanceBox_WM,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *frmBalanceBox_WM::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *frmBalanceBox_WM::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_frmBalanceBox_WM.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int frmBalanceBox_WM::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 14;
    }
    return _id;
}

// SIGNAL 0
void frmBalanceBox_WM::valueChange(QByteArray _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
