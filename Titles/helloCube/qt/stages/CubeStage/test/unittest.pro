TARGET = unittest

CUBE_PARTS = CubeStage
include($$PWD/../../../cubeapp.pri)

SOURCES += \
    main.cpp \
    rtestubs.cpp
