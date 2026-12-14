TARGET = imagetest

CONFIG += imageactor

# This title has no workprint: it makes its actor itself.
include($$PWD/../../../qtplayprint.pri)

SOURCES += \
    main.cpp \
    title.cpp \
    callback.cpp \
    rtestubs.cpp

HEADERS += \
    mlPlatformData.h \
    callback.h

# The image that the title shows, beside the program.
unix {
    copyfiles.commands += cp $$PWD/wwlogo.png .
}
QMAKE_EXTRA_TARGETS += copyfiles
POST_TARGETDEPS += copyfiles
