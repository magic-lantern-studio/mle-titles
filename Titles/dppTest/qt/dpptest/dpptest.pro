TARGET = dpptest

CONFIG += imageactor
WORKPRINT = $$PWD/../workprints/DppImageTest
MEDIA = $$PWD/media/wwlogo.png
include($$PWD/../../../qtplayprint.pri)

SOURCES += \
    main.cpp \
    title.cpp \
    callback.cpp

HEADERS += \
    mlPlatformData.h \
    callback.h

DISTFILES += \
    ../workprints/Mle2dSet.wpd \
    ../workprints/MleImageActor.wpd \
    ../workprints/MleImageRole.wpd \
    ../workprints/DppImageTest.dwp
