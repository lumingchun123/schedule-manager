QT       += core gui multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17



# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    command.cpp \
    crypto.cpp \
    main.cpp \
    reminder.cpp \
    task.cpp \
    task_manager.cpp \
    user.cpp    \
    ring_window.cpp \
    voice2task.cpp \
    voice_control_window.cpp
HEADERS += \
    addtask_dialog.h \
    command.h \
    crypto.h \
    login_dialog.h \
    mainwindow.h \
    progressing.h \
    reminder.h \
    task.h \
    task_manager.h \
    ring_window.h \
    user.h \
    voice_control_window.h \
    voice2task.h



FORMS +=

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


