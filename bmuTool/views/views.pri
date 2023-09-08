#include($$PWD/BmsRealtimeView/BmsRealtimeView.pri)
include($$PWD/UpdateDialog/UpdateDialog.pri)
include($$PWD/frmbalancebox/frmbalancebox.pri)
include($$PWD/frmbalancebox_WM/frmbalancebox_WM.pri)
include($$PWD/SaveLog/savelog.pri)

FORMS += \
$$PWD/bmudebug.ui     $$PWD/frmaddrbox.ui \
    $$PWD/localidsetform.ui \
    $$PWD/mainform.ui

HEADERS += \
    $$PWD/bmudebug.h $$PWD/can_protocol.h \
    $$PWD/buttondelegate.h \
    $$PWD/localidsetform.h \
    $$PWD/mainform.h \
    $$PWD/singlebmumodel.h $$PWD/frmaddrbox.h

SOURCES += \
    $$PWD/bmudebug.cpp \
    $$PWD/buttondelegate.cpp \
    $$PWD/can_protocol.cpp \
    $$PWD/localidsetform.cpp \
    $$PWD/mainform.cpp \
    $$PWD/singlebmumodel.cpp $$PWD/frmaddrbox.cpp

