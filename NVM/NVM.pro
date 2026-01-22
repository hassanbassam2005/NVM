QT += core gui widgets network

CONFIG += c++17

SOURCES += \
    captureworker.cpp \
    main.cpp \
    mainwindow.cpp \
    packetdecoder.cpp \
    statsstore.cpp \
    topipmodel.cpp

HEADERS += \
    captureworker.h \
    mainwindow.h \
    packetdecoder.h \
    statsstore.h \
    topipmodel.h

FORMS += \
    mainwindow.ui

# Npcap SDK
INCLUDEPATH += C:/Users/think/Downloads/npcap-sdk-1.15/Include

# Libraries (64-bit MinGW build)
LIBS += -LC:/Users/think/Downloads/npcap-sdk-1.15/Lib/x64 -lwpcap -lPacket -lws2_32
