include($$PWD/../../../cube.pri)

TEMPLATE = lib
CONFIG += plugin no_plugin_name_prefix
TARGET = CubeActor$$LIB_SUFFIX

DEFINES += CUBEACTOR_LIBRARY

SOURCES += \
    CubeActor.cpp

HEADERS += \
    $$PWD/../../../include/CubeActor.h \
    $$PWD/../../../include/CubeActor_global.h

macx {
    # Set the LFLAGS so that dynamic libraries behave like Linux DSOs.
    QMAKE_LFLAGS += -undefined suppress -flat_namespace
}

# Default rules for deployment, into MLE_ROOT.
unix {
    target.path = $$CUBE_LIB_DIR
    headers.path = $$MLE_ROOT/include/mle/qt
    headers.files = $$HEADERS
    INSTALLS += target headers
}
