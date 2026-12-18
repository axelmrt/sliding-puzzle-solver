
QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = JeuTaquin

# Chemins des répertoires
INCLUDEPATH += $$PWD/include

OBJECTS_DIR = $$PWD/build/obj
DESTDIR = $$PWD/bin

MOC_DIR = $$PWD/build/moc
RCC_DIR = $$PWD/build/rcc
UI_DIR = $$PWD/include

# Sources
SOURCES += \
    $$PWD/src/main.cpp \
    $$PWD/src/mainwindow.cpp \
    $$PWD/src/taquin.cpp \
    $$PWD/src/solver.cpp \
    $$PWD/src/fileload.cpp

# Headers
HEADERS += \
    $$PWD/include/mainwindow.h \
    $$PWD/include/taquin.h \
    $$PWD/include/solver.h \
    $$PWD/include/fileload.h

# Interface Qt Designer
FORMS += \
    mainwindow.ui
