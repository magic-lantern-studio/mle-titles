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

# The SpinnerActor of the mtea title, for the Linux Rehearsal Player: a module
# that the player loads by the name of its class to play mtea.dwp (the same
# target as the autotools build in this directory). The Linux runtime title is
# built in Titles/mtea/linux; its mastering needs the SpinnerActor workprints
# that this project installs, so install this project first.
#
#   cmake -S Titles/mtea/build/linux -B build/mtea \
#         -DCMAKE_BUILD_TYPE=Release \
#         -DCMAKE_INSTALL_PREFIX="$MLE_ROOT"
#   cmake --build build/mtea
#   cmake --install build/mtea

# Stop if cmake version is below 3.10
cmake_minimum_required(VERSION 3.10 FATAL_ERROR)

# Project name and enable C++ support
project(SpinnerActor VERSION 1.0.0 LANGUAGES CXX)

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

# Fail early if the headers that the actor uses are not installed.
foreach(header mle/mlTypes.h mle/MleActor.h mle/MleScheduler.h mle/MleDirector.h
               mle/propdef.h math/vector.h math/rotation.h)
  if (NOT EXISTS $ENV{MLE_ROOT}/include/${header})
    message(FATAL_ERROR
      "Could not find $ENV{MLE_ROOT}/include/${header}. "
      "Install mle-core-util, mle-core-dwp, mle-core-mlert and the mle-parts into MLE_ROOT first.")
  endif()
endforeach()

# Specify the compiler macro definitions
add_compile_definitions(
  MLE_REHEARSAL
  MLE_DIGITAL_WORKPRINT
  MLE_NOT_UTIL_DLL
  MLE_NOT_MATH_DLL
  MLE_NOT_DWP_DLL
  MLE_NOT_RUNTIME_DLL
  MLE_NOT_3DMODELCARRIER_DLL
  MLE_NOT_3DCOLORMAPCARRIER_DLL
  MLE_NOT_3DTEXTUREMAPCARRIER_DLL
  MLE_NOT_3DTRANSFORMCARRIER_DLL
  MLE_NOT_PROPERTY_DLL
  MLE_NOT_SPINNERACTOR_DLL
  $<$<CONFIG:Debug>:MLE_DEBUG>)

set(MTEA_SRC ${CMAKE_CURRENT_SOURCE_DIR}/../../src)

include_directories(
  ${MTEA_SRC}
  $ENV{MLE_ROOT}/include)

# The player looks for the module by the name of its class: SpinnerActor.so.
add_library(SpinnerActor MODULE ${MTEA_SRC}/spinnera.cxx)
set_target_properties(SpinnerActor PROPERTIES PREFIX "")
target_compile_options(SpinnerActor PRIVATE $<$<CONFIG:Debug>:-O0>)
install(TARGETS SpinnerActor LIBRARY DESTINATION lib/rehearsal)

# Install the header file, and the workprints that mtea.dwp includes
# ($MLE_WORKPRINTS/Titles/mtea/src/SpinnerActor.wpd).
install(FILES ${MTEA_SRC}/spinnera.h DESTINATION include/mle)
install(
  FILES
    ${MTEA_SRC}/SpinnerActor.wpd
    ${MTEA_SRC}/SpinnerActor.wpa
  DESTINATION
    include/Titles/mtea/src)

# Uninstall the module and files
add_custom_target("uninstall" COMMENT "Uninstall installed files")
add_custom_command(
  TARGET "uninstall"
  POST_BUILD
  COMMENT "Uninstall files with install_manifest.txt"
  COMMAND xargs rm -vf < install_manifest.txt || echo Nothing in
          install_manifest.txt to be uninstalled!)
