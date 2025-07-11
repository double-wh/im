#-------------------------------------------------
#
# Project created by QtCreator 2025-07-07T16:10:48
#
#-------------------------------------------------

QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = intelligentCommunity
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

SOURCES += \
        main.cpp \
        mainwindow.cpp \
    userlogin.cpp \
    managerwindow.cpp \
    workerwindow.cpp \
    userwindow.cpp \
    sqlmng.cpp \
    user_info.cpp \
    parking_info.cpp \
    repair_info.cpp \
    payment_info.cpp \
    manager_canshu.cpp \
    manager_chushi.cpp \
    manager_kaoqin.cpp \
    manager_pijia.cpp \
    wuyemanagerwindow.cpp \
    user_car.cpp \
    user_payment.cpp \
    user_repair.cpp \
    carparking_a.cpp \
    add_attend.cpp

HEADERS += \
        mainwindow.h \
    userlogin.h \
    managerwindow.h \
    workerwindow.h \
    userwindow.h \
    sqlmng.h \
    user_info.h \
    parking_info.h \
    repair_info.h \
    payment_info.h \
    manager_canshu.h \
    manager_chushi.h \
    manager_kaoqin.h \
    manager_pijia.h \
    wuyemanagerwindow.h \
    user_car.h \
    user_payment.h \
    user_repair.h \
    carparking_a.h \
    add_attend.h


FORMS += \
        mainwindow.ui \
    userlogin.ui \
    managerwindow.ui \
    workerwindow.ui \
    userwindow.ui \
    user_info.ui \
    parking_info.ui \
    repair_info.ui \
    payment_info.ui \
    manager_canshu.ui\
    manager_chushi.ui \
    manager_kaoqin.ui \
    manager_pijia.ui \
    wuyemanagerwindow.ui \
    user_car.ui \
    user_payment.ui \
    user_repair.ui \
    carparking_a.ui \
    add_attend.ui


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    ../res/res.qrc
