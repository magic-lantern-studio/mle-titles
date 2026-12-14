# The SpinnerActor of the mtea title, a rehearsal module for the Qt Runtime
# Engine. Build and install the Magic Lantern core libraries and the Qt builds
# of mle-core-mlert and mle-parts first.

TEMPLATE = lib
CONFIG += c++11 plugin no_plugin_name_prefix
QT += widgets

TARGET = SpinnerActor

DEFINES += SPINNERACTOR_LIBRARY

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

DEFINES += \
    MLE_QT \
    MLE_REHEARSAL \
    MLE_DIGITAL_WORKPRINT \
    MLE_NOT_UTIL_DLL \
    MLE_NOT_MATH_DLL \
    MLE_NOT_DWP_DLL \
    MLE_NOT_RUNTIME_DLL \
    MLE_NOT_PROPERTY_DLL \
    MLE_NOT_SPINNERACTOR_DLL

# The Debug module is named with a "d".
CONFIG(debug, debug|release) {
    TARGET = $${TARGET}d
    DEFINES += MLE_DEBUG
}

# MLE_ROOT, /opt/MagicLantern if not set, has the headers of the other
# libraries and takes the install.
MLE_ROOT = $$(MLE_ROOT)
isEmpty(MLE_ROOT): MLE_ROOT = /opt/MagicLantern

SRC = $$PWD/../../../src

INCLUDEPATH += $$SRC $$MLE_ROOT/include

SOURCES += \
    $$SRC/spinnera.cxx

HEADERS += \
    $$SRC/spinnera.h

macx {
    # Set the LFLAGS so that dynamic libraries behave like Linux DSOs.
    QMAKE_LFLAGS += -undefined suppress -flat_namespace
}

# Default rules for deployment, into MLE_ROOT. mtea.dwp includes the
# workprints as $MLE_WORKPRINTS/Titles/mtea/src/SpinnerActor.wpd.
unix {
    target.path = $$MLE_ROOT/lib/rehearsal
    headers.path = $$MLE_ROOT/include/mle
    headers.files = $$HEADERS
    workprints.path = $$MLE_ROOT/include/Titles/mtea/src
    workprints.files = $$SRC/SpinnerActor.wpd $$SRC/SpinnerActor.wpa
    INSTALLS += target headers workprints
}
