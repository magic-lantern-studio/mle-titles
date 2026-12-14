# Settings shared by the Qt projects of the HelloCube title, a workprint title
# for the inventor variant of the Qt Runtime Engine. Build and install the
# Magic Lantern core libraries and the Qt builds of mle-core-mlert, mle-parts
# and mle-loaders first.

CONFIG += c++11
QT += widgets

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

DEFINES += \
    MLE_QT \
    MLE_DIGITAL_WORKPRINT \
    MLE_NOT_UTIL_DLL \
    MLE_NOT_MATH_DLL \
    MLE_NOT_DWP_DLL \
    MLE_NOT_RUNTIME_DLL \
    MLE_NOT_PROPERTY_DLL \
    MLE_NOT_3DROLE_DLL \
    MLE_NOT_3DSET_DLL \
    MLE_NOT_IVSTAGE_DLL

# The Debug libraries are named with a "d".
CONFIG(debug, debug|release) {
    DEFINES += MLE_DEBUG
    LIB_SUFFIX = d
}

# MLE_ROOT, /opt/MagicLantern if not set, has the other libraries and takes
# the install.
MLE_ROOT = $$(MLE_ROOT)
isEmpty(MLE_ROOT): MLE_ROOT = /opt/MagicLantern

CUBE_LIB_DIR = $$MLE_ROOT/lib/inventor

INCLUDEPATH += $$PWD/include $$MLE_ROOT/include /usr/local/include
