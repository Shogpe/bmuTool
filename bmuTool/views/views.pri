#include($$PWD/BmsRealtimeView/BmsRealtimeView.pri)
include($$PWD/UpdateDialog/UpdateDialog.pri)
include($$PWD/frmbalancebox/frmbalancebox.pri)
##include($$PWD/frmbalancebox_WM/frmbalancebox_WM.pri)
include($$PWD/frmbalancebox_WP/frmbalancebox_WP.pri)
include($$PWD/frmbalancebox_W/frmbalancebox_W.pri)
include($$PWD/frmbalancebox_M/frmbalancebox_M.pri)
include($$PWD/SaveLog/savelog.pri)

FORMS += \
    $$PWD/balviewblock.ui \
$$PWD/bmudebug.ui     $$PWD/frmaddrbox.ui \
    $$PWD/debugrw.ui \
    $$PWD/extremumform.ui \
    $$PWD/localidsetform.ui \
    $$PWD/mainform.ui \
    $$PWD/resoveform.ui

HEADERS += \
    $$PWD/balviewblock.h \
    $$PWD/bmudebug.h $$PWD/can_protocol.h \
    $$PWD/buttondelegate.h \
    $$PWD/debugrw.h \
    $$PWD/extremumform.h \
    $$PWD/localidsetform.h \
    $$PWD/mainform.h \
    $$PWD/resoveform.h \
    $$PWD/singlebmumodel.h $$PWD/frmaddrbox.h

SOURCES += \
    $$PWD/balviewblock.cpp \
    $$PWD/bmudebug.cpp \
    $$PWD/buttondelegate.cpp \
    $$PWD/can_protocol.cpp \
    $$PWD/debugrw.cpp \
    $$PWD/extremumform.cpp \
    $$PWD/localidsetform.cpp \
    $$PWD/mainform.cpp \
    $$PWD/resoveform.cpp \
    $$PWD/singlebmumodel.cpp $$PWD/frmaddrbox.cpp

