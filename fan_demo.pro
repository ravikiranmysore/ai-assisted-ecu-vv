TEMPLATE = app
CONFIG += console c++17
CONFIG -= qt app_bundle

TARGET = fan_demo
INCLUDEPATH += $$PWD/src

HEADERS += \
    $$PWD/src/interfaces.h \
    $$PWD/src/fan_controller.h

SOURCES += \
    $$PWD/src/fan_controller.cpp \
    $$PWD/demo/main.cpp
