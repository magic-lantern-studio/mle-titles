# COPYRIGHT_BEGIN
#
# The MIT License (MIT)
#
# Copyright (c) 2026 Wizzer Works
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
#
#  For information concerning this header file, contact Mark S. Millard,
#  of Wizzer Works at msm@wizzerworks.com.
#
#  More information concerning Wizzer Works may be found at
#
#      http://www.wizzerworks.com
#
# COPYRIGHT_END

# The Linux runtime Null title. It is linked with the same libraries as the
# autotools build (src/Makefile.am), found where the CMake builds of the other
# Magic Lantern repositories install them. The generated sources and the
# Digital Playprint are made from workprints/null.dwp with the mastering tools
# of mle-core-dpp, as master.sh does:
#
#   cmake -S Titles/null/linux/null -B build/null \
#         -DCMAKE_BUILD_TYPE=Release \
#         -DCMAKE_INSTALL_PREFIX="$MLE_ROOT" \
#         -DCMAKE_PREFIX_PATH="$MLE_ROOT;$COIN_ROOT;$SOXT_ROOT"

# Stop if cmake version is below 3.10
cmake_minimum_required(VERSION 3.10 FATAL_ERROR)

# Project name and enable C++ support
project(null VERSION 1.0.0 LANGUAGES CXX)

# Require C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Specify Debug postfix
set(CMAKE_DEBUG_POSTFIX "d")

# Check for Magic Lantern environment variables
if (DEFINED ENV{MLE_ROOT})
  message(STATUS "MLE_ROOT=" $ENV{MLE_ROOT})
else()
  message(STATUS "MLE_ROOT NOT SET")
  set(ENV{MLE_ROOT} "/opt/MagicLantern")
  message(STATUS "Using " $ENV{MLE_ROOT})
endif()
set(PARTS_LIB_DIR $ENV{MLE_ROOT}/lib/runtime)

# A Debug library has the postfix d (libmlertd.so, Mle2dSetd.so).
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
  set(POSTFIX d)
else()
  set(POSTFIX "")
endif()

# The Runtime Engine (mlert) and the loaders (mlloaders) are in lib/runtime,
# the Digital Playprint library (playprint) and the other Core libraries in lib.
set(LIBS mlert mlloaders playprint mlmath mlutil)
foreach(lib ${LIBS})
  string(TOUPPER ${lib} upper)
  if (lib MATCHES "^(mlert|mlloaders)$")
    set(hint ${PARTS_LIB_DIR})
  else()
    set(hint $ENV{MLE_ROOT}/lib)
  endif()
  find_library(${upper}_LIBRARY NAMES ${lib}${POSTFIX} HINTS ${hint} NO_DEFAULT_PATH)
  if (NOT ${upper}_LIBRARY)
    message(FATAL_ERROR
      "Could not find lib${lib}${POSTFIX} in ${hint}. Install mle-core-util, "
      "mle-core-math, mle-core-dpp, mle-core-mlert and mle-loaders into MLE_ROOT first.")
  endif()
  message(STATUS "Using ${${upper}_LIBRARY}")
  list(APPEND CORE_LIBRARIES ${${upper}_LIBRARY})
endforeach()

# Coin and SoXt.
find_library(COIN_LIBRARY NAMES Coin)
find_library(SOXT_LIBRARY NAMES SoXt)
# Motif (which SoXt uses) must be loaded before Xt: it replaces the vendor
# shell of Xt, and with Xt first SoXt fails with an X error (BadWindow).
find_library(XM_LIBRARY NAMES Xm)
find_library(XT_LIBRARY NAMES Xt)
find_path(COIN_INCLUDE_DIR Inventor/SoDB.h)
find_path(SOXT_INCLUDE_DIR Inventor/Xt/SoXt.h)
foreach(var COIN_LIBRARY SOXT_LIBRARY XM_LIBRARY XT_LIBRARY COIN_INCLUDE_DIR SOXT_INCLUDE_DIR)
  if (NOT ${var})
    message(FATAL_ERROR "${var} not found: install Coin, SoXt, Motif and Xt, "
      "and give their prefix in CMAKE_PREFIX_PATH")
  endif()
  message(STATUS "Using ${${var}}")
endforeach()

# The parts that the title is linked with, as in the autotools build. The
# modules have no soname and no lib prefix: they are linked by file name
# (-l:file), and found at run time through LD_LIBRARY_PATH.
set(PARTS_LINKED MleIvStage Mle2dSet)
foreach(part ${PARTS_LINKED})
  set(file ${part}${POSTFIX}.so)
  if (NOT EXISTS ${PARTS_LIB_DIR}/${file})
    message(FATAL_ERROR "Could not find ${PARTS_LIB_DIR}/${file}. "
      "Install the mle-parts into MLE_ROOT first.")
  endif()
  list(APPEND PARTS_LIBRARIES -l:${file})
endforeach()

# The mastering tools of mle-core-dpp, and the workprints that the Null
# workprint includes (installed by the mle-parts sets).
foreach(tool gengroup genscene genmedia gentables genppscript gendpp)
  find_program(${tool}_EXECUTABLE ${tool} HINTS $ENV{MLE_ROOT}/bin NO_DEFAULT_PATH)
  if (NOT ${tool}_EXECUTABLE)
    message(FATAL_ERROR "Could not find ${tool} in $ENV{MLE_ROOT}/bin. Install mle-core-dpp into MLE_ROOT first.")
  endif()
endforeach()
set(WORKPRINTS_DIR $ENV{MLE_ROOT}/include)
if (NOT EXISTS ${WORKPRINTS_DIR}/Parts/sets/workprints/MleIv2dSet.wpf)
  message(FATAL_ERROR "Could not find ${WORKPRINTS_DIR}/Parts/sets/workprints/MleIv2dSet.wpf. "
    "Install the mle-parts sets into MLE_ROOT first.")
endif()

# Generate the Group, Scene and Media Reference chunks, the tables and the
# Digital Playprint of the title (see master.sh). The tools do not create the
# generated directory.
set(GEN_DIR ${CMAKE_CURRENT_BINARY_DIR}/gen)
set(WORKPRINT ${CMAKE_CURRENT_SOURCE_DIR}/workprints/null.dwp)
file(MAKE_DIRECTORY ${GEN_DIR})
set(MASTER_ENV ${CMAKE_COMMAND} -E env
  MLE_WORKPRINTS=${WORKPRINTS_DIR}
  LD_LIBRARY_PATH=$ENV{MLE_ROOT}/lib)
add_custom_command(
  OUTPUT ${GEN_DIR}/mlchunk.cxx ${GEN_DIR}/mltables.cxx ${GEN_DIR}/null.dpp
  COMMAND ${MASTER_ENV} ${gengroup_EXECUTABLE} -l -d gen linux ${WORKPRINT} actorid.h groupid.h
  COMMAND ${MASTER_ENV} ${genscene_EXECUTABLE} -l -d gen linux ${WORKPRINT} sceneid.h
  COMMAND ${MASTER_ENV} ${genmedia_EXECUTABLE} -l -d gen linux ${WORKPRINT} null.BOM
  COMMAND ${MASTER_ENV} ${gentables_EXECUTABLE} -d gen linux ${WORKPRINT}
  COMMAND ${MASTER_ENV} ${genppscript_EXECUTABLE} -d gen linux ${WORKPRINT} null.dpp null.py mlchunk
  COMMAND ${MASTER_ENV} ${gendpp_EXECUTABLE} -l -s gen -d gen linux ${WORKPRINT} gen/null.py
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
  DEPENDS ${WORKPRINT} ${WORKPRINTS_DIR}/Parts/sets/workprints/MleIv2dSet.wpf
  COMMENT "Mastering the Null title"
  VERBATIM)

# Specify the compiler macro definitions
add_compile_definitions(
  MLE_DIGITAL_PLAYPRINT
  MLE_NOT_UTIL_DLL
  MLE_NOT_MATH_DLL
  MLE_NOT_RUNTIME_DLL
  MLE_NOT_IVSTAGE_DLL
  MLE_NOT_2DSET_DLL
  $<$<CONFIG:Debug>:MLE_DEBUG>)

# The title. --no-as-needed keeps the libraries that only the modules use
# (Coin, SoXt).
add_executable(null
  src/main.cpp
  src/callback.cpp
  src/title.cpp
  ${GEN_DIR}/mlchunk.cxx
  ${GEN_DIR}/mltables.cxx)
target_include_directories(null PRIVATE ${GEN_DIR} $ENV{MLE_ROOT}/include
  ${COIN_INCLUDE_DIR} ${SOXT_INCLUDE_DIR})
target_link_options(null PRIVATE -Wl,--no-as-needed -L${PARTS_LIB_DIR})
target_link_libraries(null
  ${CORE_LIBRARIES}
  ${PARTS_LIBRARIES}
  ${SOXT_LIBRARY}
  ${COIN_LIBRARY}
  ${XM_LIBRARY}
  ${XT_LIBRARY}
  ${CMAKE_DL_LIBS})
install(TARGETS null RUNTIME DESTINATION bin/runtime)
install(FILES ${GEN_DIR}/null.dpp DESTINATION bin/runtime)
