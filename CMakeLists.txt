cmake_minimum_required(VERSION 3.25)

project(BettaByte VERSION 0.1.0 LANGUAGES CXX)

include(CTest)
include(FetchContent)

option(BETTABYTE_FETCH_RAYLIB "Fetch raylib when it is not installed" ON)
option(BETTABYTE_BUILD_TESTS "Build unit tests" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion)
endif()

find_package(raylib 5.0 QUIET)
if(NOT raylib_FOUND AND BETTABYTE_FETCH_RAYLIB)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
  )
  FetchContent_MakeAvailable(raylib)
endif()

if(NOT TARGET raylib)
  message(FATAL_ERROR "raylib was not found. Install raylib or configure -DBETTABYTE_FETCH_RAYLIB=ON.")
endif()

add_executable(bettabyte
  src/main.cpp
  src/core/application.cpp
  src/core/application.h
  src/core/version.h
)
target_include_directories(bettabyte PRIVATE src)
target_link_libraries(bettabyte PRIVATE raylib)

if(WIN32)
  target_link_libraries(bettabyte PRIVATE winmm)
endif()

if(BETTABYTE_BUILD_TESTS)
  add_executable(bettabyte_unit_tests tests/unit/smoke_tests.cpp)
  target_include_directories(bettabyte_unit_tests PRIVATE src)
  add_test(NAME bettabyte.unit COMMAND bettabyte_unit_tests)
endif()

install(TARGETS bettabyte RUNTIME DESTINATION bin)
install(DIRECTORY presets DESTINATION share/bettabyte)
install(DIRECTORY shaders DESTINATION share/bettabyte)
