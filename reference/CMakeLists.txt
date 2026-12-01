cmake_minimum_required(VERSION 3.25)
project(bk48xx VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

# Tests are host-only.
if(CMAKE_CROSSCOMPILING OR CMAKE_SYSTEM_NAME STREQUAL "Generic")
  set(_bk_tests_default OFF)
else()
  set(_bk_tests_default ON)
endif()
option(BK48XX_BUILD_TESTS "Build host tests" ${_bk_tests_default})

set(BK48XX_WARNINGS -Wall -Wextra -Werror -pedantic -Wshadow -Wconversion -Wsign-conversion)

# Library sources: the expected set, ignoring files that are not written yet.
set(_bk_sources)
foreach(f bk48xx_bus.c bk4819.c bk4829.c)
  if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/src/${f})
    list(APPEND _bk_sources src/${f})
  else()
    message(STATUS "bk48xx: src/${f} not present, skipped")
  endif()
endforeach()

add_library(bk48xx STATIC ${_bk_sources})
target_include_directories(bk48xx PUBLIC include)
target_compile_options(bk48xx PRIVATE ${BK48XX_WARNINGS})

if(BK48XX_BUILD_TESTS)
  enable_testing()

  add_library(bk48xx_testlib STATIC tests/mock_bus.c tests/golden_runner.c)
  target_include_directories(bk48xx_testlib PUBLIC tests tests/golden)
  target_link_libraries(bk48xx_testlib PUBLIC bk48xx)
  target_compile_options(bk48xx_testlib PRIVATE ${BK48XX_WARNINGS})

  # One executable per suite.
  set(_bk_suites test_bus test_bk4829_units test_bk4819_units test_golden_bk4819 test_golden_bk4829)
  foreach(s ${_bk_suites})
    add_executable(${s} tests/${s}.c)
    target_link_libraries(${s} PRIVATE bk48xx_testlib)
    target_compile_options(${s} PRIVATE ${BK48XX_WARNINGS})
    add_test(NAME ${s} COMMAND ${s})
  endforeach()
endif()
