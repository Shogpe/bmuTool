/****************************************************************************
** Meta object code from reading C++ file 'mainform.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.10)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../bmuTool/views/mainform.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainform.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.10. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CanReadThread_t {
    QByteArrayData data[5];
    char stringdata0[46];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CanReadThread_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CanReadThread_t qt_meta_stringdata_CanReadThread = {
    {
QT_MOC_LITERAL(0, 0, 13), // "CanReadThread"
QT_MOC_LITERAL(1, 14, 12), // "receive_data"
QT_MOC_LITERAL(2, 27, 0), // ""
QT_MOC_LITERAL(3, 28, 13), // "can_message_t"
QT_MOC_LITERAL(4, 42, 3) // "msg"

    },
    "CanReadThread\0receive_data\0\0can_message_t\0"
    "msg"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CanReadThread[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       1,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   19,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,

       0        // eod
};

void CanReadThread::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CanReadThread *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->receive_data((*reinterpret_cast< can_message_t(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (CanReadThread::*)(can_message_t );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&CanReadThread::receive_data)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject CanReadThread::staticMetaObject = { {
    QMetaObject::SuperData::link<QThread::staticMetaObject>(),
    qt_meta_stringdata_CanReadThread.data,
    qt_meta_data_CanReadThread,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *CanReadThread::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CanReadThread::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CanReadThread.stringdata0))
        return static_cast<void*>(this);
    return QThread::qt_metacast(_clname);
}

int CanReadThread::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QThread::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 1)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 1;
    }
    return _id;
}

// SIGNAL 0
void CanReadThread::receive_data(can_message_t _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
struct qt_meta_stringdata_pageListView_t {
    QByteArrayData data[9];
    char stringdata0[87];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_pageListView_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_pageListView_t qt_meta_stringdata_pageListView = {
    {
QT_MOC_LITERAL(0, 0, 12), // "pageListView"
QT_MOC_LITERAL(1, 13, 13), // "remove_device"
QT_MOC_LITERAL(2, 27, 0), // ""
QT_MOC_LITERAL(3, 28, 5), // "index"
QT_MOC_LITERAL(4, 34, 13), // "change_device"
QT_MOC_LITERAL(5, 48, 10), // "add_device"
QT_MOC_LITERAL(6, 59, 9), // "device_ip"
QT_MOC_LITERAL(7, 69, 13), // "insert_device"
QT_MOC_LITERAL(8, 83, 3) // "row"

    },
    "pageListView\0remove_device\0\0index\0"
    "change_device\0add_device\0device_ip\0"
    "insert_device\0row"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_pageListView[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    1,   34,    2, 0x0a /* Public */,
       4,    1,   37,    2, 0x0a /* Public */,
       5,    1,   40,    2, 0x0a /* Public */,
       7,    2,   43,    2, 0x0a /* Public */,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,    8,    6,

       0        // eod
};

void pageListView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<pageListView *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->remove_device((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->change_device((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 2: _t->add_device((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->insert_device((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject pageListView::staticMetaObject = { {
    QMetaObject::SuperData::link<ListView::staticMetaObject>(),
    qt_meta_stringdata_pageListView.data,
    qt_meta_data_pageListView,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *pageListView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *pageListView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_pageListView.stringdata0))
        return static_cast<void*>(this);
    return ListView::qt_metacast(_clname);
}

int pageListView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ListView::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 4;
    }
    return _id;
}
struct qt_meta_stringdata_MainForm_t {
    QByteArrayData data[22];
    char stringdata0[303];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MainForm_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MainForm_t qt_meta_stringdata_MainForm = {
    {
QT_MOC_LITERAL(0, 0, 8), // "MainForm"
QT_MOC_LITERAL(1, 9, 20), // "RxThreadIsRunChanged"
QT_MOC_LITERAL(2, 30, 0), // ""
QT_MOC_LITERAL(3, 31, 8), // "deal_msg"
QT_MOC_LITERAL(4, 40, 3), // "msg"
QT_MOC_LITERAL(5, 44, 13), // "listMenuClick"
QT_MOC_LITERAL(6, 58, 3), // "pos"
QT_MOC_LITERAL(7, 62, 8), // "btnClick"
QT_MOC_LITERAL(8, 71, 19), // "RefreshAddrTimerOut"
QT_MOC_LITERAL(9, 91, 17), // "RefreshUITimerOut"
QT_MOC_LITERAL(10, 109, 33), // "on_cbProtoVer_currentIndexCha..."
QT_MOC_LITERAL(11, 143, 5), // "index"
QT_MOC_LITERAL(12, 149, 8), // "GetMCUID"
QT_MOC_LITERAL(13, 158, 2), // "id"
QT_MOC_LITERAL(14, 161, 9), // "uint16_t&"
QT_MOC_LITERAL(15, 171, 6), // "mcu_id"
QT_MOC_LITERAL(16, 178, 12), // "ClearAddrMap"
QT_MOC_LITERAL(17, 191, 31), // "on_pb_update_app_status_clicked"
QT_MOC_LITERAL(18, 223, 32), // "on_pb_update_boot_status_clicked"
QT_MOC_LITERAL(19, 256, 11), // "menuClicked"
QT_MOC_LITERAL(20, 268, 29), // "on_cb_ListenOnly_stateChanged"
QT_MOC_LITERAL(21, 298, 4) // "arg1"

    },
    "MainForm\0RxThreadIsRunChanged\0\0deal_msg\0"
    "msg\0listMenuClick\0pos\0btnClick\0"
    "RefreshAddrTimerOut\0RefreshUITimerOut\0"
    "on_cbProtoVer_currentIndexChanged\0"
    "index\0GetMCUID\0id\0uint16_t&\0mcu_id\0"
    "ClearAddrMap\0on_pb_update_app_status_clicked\0"
    "on_pb_update_boot_status_clicked\0"
    "menuClicked\0on_cb_ListenOnly_stateChanged\0"
    "arg1"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MainForm[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      13,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   79,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    1,   80,    2, 0x0a /* Public */,
       5,    1,   83,    2, 0x08 /* Private */,
       7,    0,   86,    2, 0x08 /* Private */,
       8,    0,   87,    2, 0x08 /* Private */,
       9,    0,   88,    2, 0x08 /* Private */,
      10,    1,   89,    2, 0x08 /* Private */,
      12,    2,   92,    2, 0x08 /* Private */,
      16,    0,   97,    2, 0x08 /* Private */,
      17,    0,   98,    2, 0x08 /* Private */,
      18,    0,   99,    2, 0x08 /* Private */,
      19,    0,  100,    2, 0x08 /* Private */,
      20,    1,  101,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::QString,    4,
    QMetaType::Void, QMetaType::QPoint,    6,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   11,
    QMetaType::Void, QMetaType::Int, 0x80000000 | 14,   13,   15,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   21,

       0        // eod
};

void MainForm::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MainForm *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->RxThreadIsRunChanged(); break;
        case 1: _t->deal_msg((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 2: _t->listMenuClick((*reinterpret_cast< const QPoint(*)>(_a[1]))); break;
        case 3: _t->btnClick(); break;
        case 4: _t->RefreshAddrTimerOut(); break;
        case 5: _t->RefreshUITimerOut(); break;
        case 6: _t->on_cbProtoVer_currentIndexChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 7: _t->GetMCUID((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< uint16_t(*)>(_a[2]))); break;
        case 8: _t->ClearAddrMap(); break;
        case 9: _t->on_pb_update_app_status_clicked(); break;
        case 10: _t->on_pb_update_boot_status_clicked(); break;
        case 11: _t->menuClicked(); break;
        case 12: _t->on_cb_ListenOnly_stateChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (MainForm::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MainForm::RxThreadIsRunChanged)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject MainForm::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_MainForm.data,
    qt_meta_data_MainForm,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *MainForm::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainForm::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MainForm.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int MainForm::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 13;
    }
    return _id;
}

// SIGNAL 0
void MainForm::RxThreadIsRunChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
