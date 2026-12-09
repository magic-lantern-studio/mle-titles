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

# What the tests run.
foreach(program bin/rehearsal/player bin/runtime/null bin/runtime/null.dpp bin/gengroup)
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

add_executable(titleTest testNull.cxx runProgram.cxx)
target_compile_definitions(titleTest PRIVATE
  MLE_ROOT="$ENV{MLE_ROOT}"
  REHEARSAL_LIBRARY_PATH="${rehearsal_path}"
  RUNTIME_LIBRARY_PATH="${runtime_path}"
  NULL_REHEARSAL_WORKPRINT="${titles}/null/rehearsal/workprints/null.dwp"
  NULL_RUNTIME_WORKPRINT="${titles}/null/linux/null/workprints/null.dwp"
  NULL_PLAYPRINT="$ENV{MLE_ROOT}/bin/runtime/null.dpp")
target_link_libraries(titleTest GTest::gtest_main X11::X11)

include(GoogleTest)
enable_testing()
gtest_discover_tests(titleTest DISCOVERY_TIMEOUT 30 PROPERTIES TIMEOUT 120)
