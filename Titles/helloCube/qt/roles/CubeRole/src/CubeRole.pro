include($$PWD/../../../cube.pri)

TEMPLATE = lib
CONFIG += plugin no_plugin_name_prefix
TARGET = CubeRole$$LIB_SUFFIX

DEFINES += CUBEROLE_LIBRARY

SOURCES += \
    CubeRole.cpp

HEADERS += \
    $$PWD/../../../include/CubeRole.h \
    $$PWD/../../../include/CubeRole_global.h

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
