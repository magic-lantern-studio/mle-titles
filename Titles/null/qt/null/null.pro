TARGET = null

WORKPRINT = $$PWD/../workprints/null
include($$PWD/../../../qtplayprint.pri)

SOURCES += \
    main.cpp \
    title.cpp \
    callback.cpp

HEADERS += \
    mlPlatformData.h \
    callback.h

# Default rules for deployment, into MLE_ROOT.
unix {
    target.path = $$MLE_ROOT/bin/runtime
    playprint.path = $$MLE_ROOT/bin/runtime
    playprint.files = $$OUT_PWD/null.dpp
    playprint.CONFIG = no_check_exist
    INSTALLS += target playprint
}
