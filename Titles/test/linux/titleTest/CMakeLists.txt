# Tests of the Linux titles. They run the programs of the titles and the
# tools as a user does, under an X server, and check what they do.
#
#   cmake -S Titles/test/linux/titleTest -B build/titleTest -DCMAKE_BUILD_TYPE=Release
#   cmake --build build/titleTest
#   xvfb-run -a ctest --test-dir build/titleTest --output-on-failure
#
# The titles, the tools and the player must be installed in $MLE_ROOT.
cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(titleTest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (NOT DEFINED ENV{MLE_ROOT})
  set(ENV{MLE_ROOT} "/opt/MagicLantern")
endif()
message(STATUS "MLE_ROOT=" $ENV{MLE_ROOT})

# A Debug library or module has the postfix d.
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
  set(POSTFIX d)
else()
  set(POSTFIX "")
endif()

# What the tests run.
foreach(program bin/rehearsal/player bin/runtime/null bin/runtime/null.dpp bin/runtime/testTitle bin/runtime/testTitle.dpp bin/gengroup
    bin/rehearsal/helloWorld bin/rehearsal/helloCube lib/rehearsal/LabelWidgetActor${POSTFIX}.so
    lib/rehearsal/CubeStage${POSTFIX}.so
    lib/rehearsal/TestTitleActor${POSTFIX}.so)
  if (NOT EXISTS $ENV{MLE_ROOT}/${program})
    message(FATAL_ERROR "Could not find $ENV{MLE_ROOT}/${program}: install the titles first.")
  endif()
endforeach()

find_package(GTest REQUIRED)
find_package(X11 REQUIRED)

# The libraries of the programs: Coin and SoXt are in COIN_ROOT and SOXT_ROOT.
set(third_party)
foreach(root COIN_ROOT SOXT_ROOT)
  if (DEFINED ENV{${root}})
    list(APPEND third_party $ENV{${root}}/lib)
  endif()
endforeach()
set(rehearsal_path $ENV{MLE_ROOT}/lib/rehearsal $ENV{MLE_ROOT}/lib ${third_party})
set(runtime_path $ENV{MLE_ROOT}/lib/runtime $ENV{MLE_ROOT}/lib ${third_party})
list(JOIN rehearsal_path ":" rehearsal_path)
list(JOIN runtime_path ":" runtime_path)

set(titles ${CMAKE_CURRENT_SOURCE_DIR}/../../..)

add_executable(titleTest testNull.cxx testHelloWorld.cxx testHelloCube.cxx testTestTitle.cxx runProgram.cxx)
target_compile_definitions(titleTest PRIVATE
  MLE_ROOT="$ENV{MLE_ROOT}"
  REHEARSAL_LIBRARY_PATH="${rehearsal_path}"
  RUNTIME_LIBRARY_PATH="${runtime_path}"
  NULL_REHEARSAL_WORKPRINT="${titles}/null/rehearsal/workprints/null.dwp"
  NULL_RUNTIME_WORKPRINT="${titles}/null/linux/null/workprints/null.dwp"
  HELLOWORLD_WORKPRINT="${titles}/helloWorld/rehearsal/workprints/HelloWorld.dwp"
  HELLOCUBE_WORKPRINT="${titles}/helloCube/rehearsal/workprints/HelloCube.dwp"
  TESTTITLE_WORKPRINT="${titles}/test/linux/testTitle/workprints/testTitle.dwp"
  TESTTITLE_PLAYPRINT="$ENV{MLE_ROOT}/bin/runtime/testTitle.dpp"
  NULL_PLAYPRINT="$ENV{MLE_ROOT}/bin/runtime/null.dpp")
target_link_libraries(titleTest GTest::gtest_main X11::X11)

include(GoogleTest)
enable_testing()
gtest_discover_tests(titleTest DISCOVERY_TIMEOUT 30 PROPERTIES TIMEOUT 120)

# The tests of the LabelWidget actor and role run in their own process: the
# sources of the title are compiled into the test, and it is linked with the
# libraries and the 3D role that the title uses.
set(label_libraries)
foreach(lib mlert dwp mlmath mlutil Coin)
  if (lib MATCHES "^(mlert|Mle3dRole)$")
    set(hint $ENV{MLE_ROOT}/lib/rehearsal)
  elseif (lib STREQUAL "Coin")
    set(hint ${third_party})
  else()
    set(hint $ENV{MLE_ROOT}/lib)
  endif()
  if (lib STREQUAL "Coin")
    find_library(LABEL_${lib}_LIBRARY NAMES Coin HINTS ${hint})
  else()
    find_library(LABEL_${lib}_LIBRARY NAMES ${lib}${POSTFIX} HINTS ${hint} NO_DEFAULT_PATH)
  endif()
  if (NOT LABEL_${lib}_LIBRARY)
    message(FATAL_ERROR "Could not find lib${lib}${POSTFIX} in ${hint}.")
  endif()
  list(APPEND label_libraries ${LABEL_${lib}_LIBRARY})
endforeach()
# The 3D role is a module, which has no prefix lib.
find_file(LABEL_Mle3dRole_LIBRARY Mle3dRole${POSTFIX}.so HINTS $ENV{MLE_ROOT}/lib/rehearsal NO_DEFAULT_PATH)
if (NOT LABEL_Mle3dRole_LIBRARY)
  message(FATAL_ERROR "Could not find Mle3dRole${POSTFIX}.so in $ENV{MLE_ROOT}/lib/rehearsal.")
endif()
get_filename_component(role_directory ${LABEL_Mle3dRole_LIBRARY} DIRECTORY)
find_path(COIN_INCLUDE_DIR Inventor/SoDB.h HINTS $ENV{COIN_ROOT}/include)
if (NOT COIN_INCLUDE_DIR)
  message(FATAL_ERROR "Could not find the Coin headers: set COIN_ROOT or CMAKE_PREFIX_PATH.")
endif()
set(label_widget ${titles}/helloWorld/rehearsal/build/linux/LabelWidget)
add_executable(labelWidgetTest testLabelWidget.cxx
  ${label_widget}/LabelWidgetActor/LabelWidgetActor.cpp
  ${label_widget}/LabelWidgetRole/LabelWidgetRole.cpp)
target_include_directories(labelWidgetTest PRIVATE ${label_widget}/include
  $ENV{MLE_ROOT}/include ${COIN_INCLUDE_DIR})
# The macros must match the libraries and the part.
target_compile_definitions(labelWidgetTest PRIVATE
  MLE_REHEARSAL
  MLE_DIGITAL_WORKPRINT
  MLE_NOT_UTIL_DLL
  MLE_NOT_MATH_DLL
  MLE_NOT_RUNTIME_DLL
  MLE_NOT_DWP_DLL
  MLE_NOT_DLL
  MLE_NOT_PROPERTY_DLL
  MLE_NOT_3DROLE_DLL
  $<$<CONFIG:Debug>:MLE_DEBUG>)
set_target_properties(labelWidgetTest PROPERTIES BUILD_RPATH "${rehearsal_path}")
target_link_options(labelWidgetTest PRIVATE -Wl,--no-as-needed
  -L${role_directory} -l:Mle3dRole${POSTFIX}.so)
target_link_libraries(labelWidgetTest GTest::gtest_main ${label_libraries} ${CMAKE_DL_LIBS})
gtest_discover_tests(labelWidgetTest DISCOVERY_TIMEOUT 30 PROPERTIES TIMEOUT 120)

# The tests of the HelloCube parts run in their own process, with a real stage.
find_library(CUBE_SOXT_LIBRARY NAMES SoXt HINTS ${third_party})
find_library(CUBE_XM_LIBRARY NAMES Xm)
find_library(CUBE_XT_LIBRARY NAMES Xt)
foreach(lib CUBE_SOXT_LIBRARY CUBE_XM_LIBRARY CUBE_XT_LIBRARY)
  if (NOT ${lib})
    message(FATAL_ERROR "Could not find ${lib}: set SOXT_ROOT or CMAKE_PREFIX_PATH.")
  endif()
endforeach()
find_path(SOXT_INCLUDE_DIR Inventor/Xt/SoXt.h HINTS $ENV{SOXT_ROOT}/include)
set(hello_cube ${titles}/helloCube/rehearsal)
add_executable(cubeTest testCube.cxx
  ${hello_cube}/src/actors/CubeActor.cpp
  ${hello_cube}/src/roles/CubeRole.cpp
  ${hello_cube}/src/sets/CubeSet.cpp
  ${hello_cube}/src/stages/CubeStage.cpp)
target_include_directories(cubeTest PRIVATE ${hello_cube}/include
  $ENV{MLE_ROOT}/include ${COIN_INCLUDE_DIR} ${SOXT_INCLUDE_DIR} ${X11_INCLUDE_DIR})
target_compile_definitions(cubeTest PRIVATE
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
set_target_properties(cubeTest PROPERTIES BUILD_RPATH "${rehearsal_path}")
target_link_options(cubeTest PRIVATE -Wl,--no-as-needed
  -L${role_directory} -l:Mle3dRole${POSTFIX}.so)
target_link_libraries(cubeTest GTest::gtest_main ${label_libraries}
  ${CUBE_SOXT_LIBRARY} ${CUBE_XM_LIBRARY} ${CUBE_XT_LIBRARY} X11::X11 ${CMAKE_DL_LIBS})
gtest_discover_tests(cubeTest DISCOVERY_TIMEOUT 30 PROPERTIES TIMEOUT 120)
