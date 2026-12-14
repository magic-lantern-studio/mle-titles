TARGET = helloworld

WORKPRINT = $$PWD/../workprints/HelloWorld
include($$PWD/../../../qtplayprint.pri)

# The title's own actor and role are linked into the program.
DEFINES += MLE_NOT_DLL

INCLUDEPATH += $$PWD/roles $$PWD/actors

SOURCES += \
    main.cpp \
    title.cpp \
    callback.cpp \
    actors/LabelWidgetActor.cpp \
    roles/LabelWidgetRole.cpp

HEADERS += \
    mlPlatformData.h \
    callback.h \
    actors/LabelWidgetActor.h \
    roles/LabelWidgetRole.h \
    WidgetRole.h \
    WidgetActor.h
