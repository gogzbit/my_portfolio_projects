QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ../../brick_game/snake/snake_controller.cpp \
    ../../brick_game/snake/snake_model.cpp \
    ../../brick_game/tetris/tetris_backend.c \
    main.cpp \
    snake_frontend.cpp

HEADERS += \
    ../../brick_game/snake/snake_controller.h \
    ../../brick_game/snake/snake_model.h \
    ../../brick_game/tetris/tetris_backend.h \
    snake_frontend.h

FORMS += \
    snake_frontend.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
