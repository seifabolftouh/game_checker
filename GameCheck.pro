QT += core gui widgets network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Enable UI processing
CONFIG += uic
CONFIG += resources_big

# The following define makes your compiler emit a warning if the file name
# conflicts with an existing library, which can cause problems at the time of linking.
DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disable all warnings up to Qt 6.0.0

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# Input
HEADERS += \
    mainwindow.h \
    hardware.h \
    checker.h \
    games_db.h \
    chatbot.h \
    chatdialog.h

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    chatbot.cpp \
    chatdialog.cpp

FORMS += \
    mainwindow.ui

RESOURCES += \
    resources.qrc