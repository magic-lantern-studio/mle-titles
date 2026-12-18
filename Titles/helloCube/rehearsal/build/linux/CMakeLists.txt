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

# The actor, role, set and stage of the Linux rehearsal HelloCube title, as
# modules that the player loads by class name. They are built against the
# headers installed in $MLE_ROOT and are not linked against the Magic Lantern
# libraries; the symbols are resolved by the player that loads them.
#
#   cmake -S Titles/helloCube/rehearsal/build/linux -B build/helloCube \
#         -DCMAKE_BUILD_TYPE=Release \
#         -DCMAKE_INSTALL_PREFIX="$MLE_ROOT" \
#         -DCMAKE_PREFIX_PATH="$MLE_ROOT;$COIN_ROOT;$SOXT_ROOT"

# Stop if cmake version is below 3.10
cmake_minimum_required(VERSION 3.13 FATAL_ERROR)

# Project name and enable C++ support
project(helloCube VERSION 1.0.0 LANGUAGES CXX)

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

# Fail early if the headers that the parts use are not installed.
foreach(header mle/mlTypes.h mle/MleActor.h mle/MleRole.h mle/MleIv3dRole.h mle/MleSet.h
    mle/MleIvStage.h mle/propdef.h)
  if (NOT EXISTS $ENV{MLE_ROOT}/include/${header})
    message(FATAL_ERROR
      "Could not find $ENV{MLE_ROOT}/include/${header}. "
      "Install mle-core-util, mle-core-mlert and the mle-parts into MLE_ROOT first.")
  endif()
endforeach()

# The parts use Open Inventor (Coin) and SoXt.
find_path(COIN_INCLUDE_DIR Inventor/SoDB.h)
find_path(SOXT_INCLUDE_DIR Inventor/Xt/SoXt.h)
find_package(X11 REQUIRED)
foreach(var COIN_INCLUDE_DIR SOXT_INCLUDE_DIR)
  if (NOT ${var})
    message(FATAL_ERROR "${var} not found: install Coin and SoXt, and give their prefix in CMAKE_PREFIX_PATH")
  endif()
endforeach()

# Specify the compiler macro definitions
add_compile_definitions(
  MLE_REHEARSAL
  MLE_DIGITAL_WORKPRINT
  MLE_NOT_UTIL_DLL
  MLE_NOT_MATH_DLL
  MLE_NOT_RUNTIME_DLL
  MLE_NOT_DWP_DLL
  MLE_NOT_DLL
  MLE_NOT_PROPERTY_DLL
  MLE_NOT_3DROLE_DLL
  MLE_NOT_3DSET_DLL
  MLE_NOT_IVSTAGE_DLL
  $<$<CONFIG:Debug>:MLE_DEBUG>)

include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}/../../include
  $ENV{MLE_ROOT}/include
  ${COIN_INCLUDE_DIR}
  ${SOXT_INCLUDE_DIR}
  ${X11_INCLUDE_DIR})

# Add a module named <name>, built from <source>. The player looks for the
# module by the name of its class.
function(add_module name source)
  add_library(${name} MODULE ${source})
  set_target_properties(${name} PROPERTIES PREFIX "")
  target_compile_options(${name} PRIVATE $<$<CONFIG:Debug>:-O0>)
  install(TARGETS ${name} LIBRARY DESTINATION lib/rehearsal)
endfunction()

set(SRC ${CMAKE_CURRENT_SOURCE_DIR}/../../src)
add_module(CubeActor ${SRC}/actors/CubeActor.cpp)
add_module(CubeRole ${SRC}/roles/CubeRole.cpp)
add_module(CubeSet ${SRC}/sets/CubeSet.cpp)
add_module(CubeStage ${SRC}/stages/CubeStage.cpp)

# CubeActor calls functions of CubeRole that are not virtual: link it to the
# CubeRole module, which is found next to it.
add_dependencies(CubeActor CubeRole)
target_link_options(CubeActor PRIVATE LINKER:--no-as-needed "-L$<TARGET_FILE_DIR:CubeRole>" "-l:$<TARGET_FILE_NAME:CubeRole>")
set_target_properties(CubeActor PROPERTIES BUILD_RPATH "\$ORIGIN" INSTALL_RPATH "\$ORIGIN")

# The title program, in HelloCube. It is also a project of its own (as
# Makefile.titles builds it), which uses the installed cube modules.
option(HELLOCUBE_BUILD_PROGRAM "Build the HelloCube program too" ON)
if (HELLOCUBE_BUILD_PROGRAM)
  add_subdirectory(HelloCube)
endif()

# Uninstall libraries
add_custom_target("uninstall" COMMENT "Uninstall installed files")
add_custom_command(
  TARGET "uninstall"
  POST_BUILD
  COMMENT "Uninstall files with install_manifest.txt"
  COMMAND xargs rm -vf < install_manifest.txt || echo Nothing in
          install_manifest.txt to be uninstalled!)
