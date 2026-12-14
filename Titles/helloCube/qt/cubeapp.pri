# Settings shared by the programs of the HelloCube title: they link the parts
# that are installed in MLE_ROOT.

include($$PWD/cube.pri)

TEMPLATE = app

# The parts are linked by file name, and kept although a program may refer to
# none of their symbols: they register their classes when they are loaded.
unix:!macx: LIBS += -Wl,--no-as-needed
LIBS += -L$$CUBE_LIB_DIR
for(part, CUBE_PARTS): LIBS += -l:$${part}$${LIB_SUFFIX}.so

LIBS += \
    -lmlert$$LIB_SUFFIX -lmlloaders$$LIB_SUFFIX \
    -L$$MLE_ROOT/lib -ldwp$$LIB_SUFFIX -lmlmath$$LIB_SUFFIX -lmlutil$$LIB_SUFFIX \
    -L/usr/local/lib -lSoQt -lCoin

unix: QMAKE_RPATHDIR += $$CUBE_LIB_DIR $$MLE_ROOT/lib /usr/local/lib
