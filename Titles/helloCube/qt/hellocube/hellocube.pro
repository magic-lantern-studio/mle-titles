TARGET = helloCube

CUBE_PARTS = CubeStage CubeSet CubeRole CubeActor
include($$PWD/../cubeapp.pri)

SOURCES += \
    callback.cpp \
    main.cpp \
    title.cpp

HEADERS += \
    callback.h \
    mlPlatformData.h

# The workprint that the title plays, beside the program.
unix {
    copyfiles.commands += cp $$PWD/../workprints/HelloCube.dwp .
}
QMAKE_EXTRA_TARGETS += copyfiles
POST_TARGETDEPS += copyfiles

DISTFILES += \
    $$PWD/../workprints/HelloCube.dwp

# Default rules for deployment, into MLE_ROOT.
unix {
    target.path = $$MLE_ROOT/bin/inventor
    INSTALLS += target
}
