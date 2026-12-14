TARGET = unittest

CUBE_PARTS = CubeStage CubeSet CubeRole
include($$PWD/../../../cubeapp.pri)

SOURCES += \
    main.cpp \
    rtestubs.cpp
