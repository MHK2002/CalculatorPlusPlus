QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = Calculator++
TEMPLATE = app

SOURCES += \
    src/main.cpp \
    src/calculator.cpp

HEADERS += \
    src/calculator.h

# Compiler flags
QMAKE_CXXFLAGS += -Wall -Wextra

# Installation
unix {
    target.path = /usr/local/bin
    INSTALLS += target
}
