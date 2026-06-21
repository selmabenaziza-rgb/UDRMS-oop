QT       += core widgets
CONFIG   += c++17
TARGET    = UDRMS
TEMPLATE  = app
FORMS += src/MainWindow.ui

SOURCES += \
    src/main.cpp \
    src/Student.cpp \
    src/Room.cpp \
    src/SingleRoom.cpp \
    src/DoubleRoom.cpp \
    src/SharedRoom.cpp \
    src/Restaurant.cpp \
    src/Dormitory.cpp \
    src/University.cpp \
    src/MainWindow.cpp

HEADERS += \
    src/Student.h \
    src/Room.h \
    src/SingleRoom.h \
    src/DoubleRoom.h \
    src/SharedRoom.h \
    src/Restaurant.h \
    src/Dormitory.h \
    src/University.h \
    src/MainWindow.h

INCLUDEPATH += src
