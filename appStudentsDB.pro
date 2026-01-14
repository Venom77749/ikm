QT       += core gui widgets sql
CONFIG   += c++17
TARGET   = appStudentsDB
TEMPLATE = app

SOURCES += main.cpp mainwindow.cpp database.cpp student.cpp
HEADERS += mainwindow.h database.h student.h

CONFIG -= app_bundle
QMAKE_CXXFLAGS += -std=c++17
