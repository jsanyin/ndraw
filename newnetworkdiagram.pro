QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    addlinkcommand.cpp \
    addnodecommand.cpp \
    customgraphicsview.cpp \
    deletenodecommand.cpp \
    interface.cpp \
    interfacelabel.cpp \
    jsonmanager.cpp \
    link.cpp \
    main.cpp \
    mainwindow.cpp \
    movenodecommand.cpp \
    node.cpp

HEADERS += \
    addlinkcommand.h \
    addnodecommand.h \
    customgraphicsview.h \
    deletenodecommand.h \
    interface.h \
    interfacelabel.h \
    jsonmanager.h \
    link.h \
    mainwindow.h \
    movenodecommand.h \
    node.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
