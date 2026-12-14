# Settings shared by the Qt titles that play a Digital Playprint. Build and
# install the Magic Lantern core libraries (with the DPP tools) and the Qt
# builds of mle-core-mlert, mle-parts and mle-loaders first.
#
# A project sets WORKPRINT to the path of its Digital Workprint, without the
# ".dwp", and MEDIA to the media files that the workprint names, before it
# includes this file. When qmake runs, the DPP tools generate the tables of the
# title and its playprint in the gen folder of the build.

TEMPLATE = app

CONFIG += c++11
QT += core gui widgets opengl

DEFINES += \
    MLE_QT \
    MLE_DIGITAL_PLAYPRINT \
    MLE_NOT_UTIL_DLL \
    MLE_NOT_MATH_DLL \
    MLE_NOT_DWP_DLL \
    MLE_NOT_DPP_DLL \
    MLE_NOT_RUNTIME_DLL \
    MLE_NOT_PROPERTY_DLL \
    MLE_NOT_2DROLE_DLL \
    MLE_NOT_2DIMAGEACTOR_DLL

# The Debug libraries are named with a "d".
CONFIG(debug, debug|release) {
    DEFINES += MLE_DEBUG
    LIB_SUFFIX = d
}

# MLE_ROOT, /opt/MagicLantern if not set, has the tools and libraries.
MLE_ROOT = $$(MLE_ROOT)
isEmpty(MLE_ROOT): MLE_ROOT = /opt/MagicLantern

# The workprints of the parts, which a title's workprint includes. As in the
# CMake builds of the titles, they are those installed in MLE_ROOT.
WORKPRINT_DIR = $$MLE_ROOT/include

!isEmpty(WORKPRINT) {
    # Generate the tables and the playprint.
    NAME = $$basename(WORKPRINT)
    DWP = $${WORKPRINT}.dwp
    GEN = $$OUT_PWD/gen

    steps = "mkdir -p gen"
    for(file, MEDIA) {
        relative = $$relative_path($$file, $$_PRO_FILE_PWD_)
        steps += "mkdir -p $$dirname(relative)"
        steps += "cp $$system_quote($$file) $$relative"
    }
    steps += \
        "gengroup -l -d gen linux:qt $$system_quote($$DWP) actorid.h groupid.h" \
        "genscene -l -d gen linux:qt $$system_quote($$DWP) sceneid.h" \
        "genmedia -l -d gen linux:qt $$system_quote($$DWP) $${NAME}.BOM" \
        "gentables -d gen linux:qt $$system_quote($$DWP)" \
        "genppscript -d gen linux:qt $$system_quote($$DWP) $${NAME}.dpp $${NAME}.tcl mlchunk" \
        "gendpp -l -s gen -d gen linux:qt $$system_quote($$DWP) gen/$${NAME}.tcl" \
        "cp gen/$${NAME}.dpp ."

    environment = \
        "export PATH=$$system_quote($$MLE_ROOT/bin):$$(PATH)" \
        "LD_LIBRARY_PATH=$$system_quote($$MLE_ROOT/lib):$$(LD_LIBRARY_PATH)" \
        "MLE_WORKPRINTS=$$system_quote($$WORKPRINT_DIR)"
    command = "cd $$system_quote($$OUT_PWD) && $$join(environment, " ") && $$join(steps, " && ")"
    !system($$command): error("Could not generate the tables of $${DWP}.")

    # Run qmake again when the workprint changes.
    QMAKE_INTERNAL_INCLUDED_FILES += $$DWP

    SOURCES += $$GEN/mltables.cxx $$GEN/mlchunk.cxx
}

INCLUDEPATH += $$_PRO_FILE_PWD_ $$OUT_PWD/gen $$MLE_ROOT/include /usr/local/include

# The Qt parts, the engine and the core libraries. The image actor is a module,
# linked by file name and kept although the title may refer to none of its
# symbols.
QTPART_LIB_DIR = $$MLE_ROOT/lib/mle/qt
PART_LIB_DIR = $$MLE_ROOT/lib/runtime

LIBS += \
    -L$$QTPART_LIB_DIR -lqtrole$$LIB_SUFFIX -lqtset$$LIB_SUFFIX \
    -lqtmref$$LIB_SUFFIX -lqtstage$$LIB_SUFFIX
contains(CONFIG, imageactor) {
    unix:!macx: LIBS += -Wl,--no-as-needed
    LIBS += -L$$PART_LIB_DIR -l:Mle2dImgActor$${LIB_SUFFIX}.so
}
LIBS += \
    -L$$PART_LIB_DIR -lmlert$$LIB_SUFFIX -lmlloaders$$LIB_SUFFIX \
    -L$$MLE_ROOT/lib -lplayprint$$LIB_SUFFIX -ldpp$$LIB_SUFFIX -ldwp$$LIB_SUFFIX \
    -lmlmath$$LIB_SUFFIX -lmlutil$$LIB_SUFFIX -lpng

unix: QMAKE_RPATHDIR += $$QTPART_LIB_DIR $$PART_LIB_DIR $$MLE_ROOT/lib /usr/local/lib
