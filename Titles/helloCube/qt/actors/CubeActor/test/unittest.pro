TARGET = unittest

CUBE_PARTS = CubeStage CubeSet CubeRole CubeActor
include($$PWD/../../../cubeapp.pri)

SOURCES += \
    main.cpp \
    rtestubs.cpp
