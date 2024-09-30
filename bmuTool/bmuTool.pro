#-------------------------------------------------
#
# Project created by QtCreator 2018-01-20T23:00:46
#
#-------------------------------------------------

QT       += core gui network
QT       += serialport
#CONFIG +=console
#CONFIG +=debug
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = BmuTool
TEMPLATE = app

CONFIG(release, debug|release){
DESTDIR     = $$PWD/../output
CONFIG += force_debug_info
CONFIG += separate_debug_info
}
win32{
LIBS += -lws2_32
CONFIG += utf8_source
#QMAKE_CXXFLAGS += -fsanitize=address -O1
#QMAKE_CFLAGS += /utf-8
#CONFIG += static_runtime
}

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

include(../3rdParty/3rdParty.pri)
include(../models/models.pri)
include(../utils/utils.pri)
#include(protocol/protocol.pri)
include(views/views.pri)
include(drivers/drivers.pri)
QMAKE_CFLAGS += "-rpath,\'\$$PWD\\lib\'"
SOURCES += appinit.cpp \
    form/notes.cpp #\
    #iconhelper.cpp
SOURCES += main.cpp    \
            form/frmmain.cpp \
            form/titlebar.cpp

HEADERS += appinit.h \
    form/notes.h #\
    #iconhelper.h
HEADERS +=  \
            form/frmmain.h \
            form/titlebar.h
HEADERS += version.h

FORMS += \
    form/frmmain.ui \
    form/notes.ui

RESOURCES   += other/app.qrc
RESOURCES   += ../theme/qss.qrc
RESOURCES   += lang/lang.qrc

RC_FILE += app.rc

TRANSLATIONS += lang/zh_CN.ts \
               lang/zh_TW.ts

