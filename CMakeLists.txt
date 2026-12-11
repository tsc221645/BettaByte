cmake_minimum_required(VERSION 3.25)

project(BettaByte VERSION 0.1.0 LANGUAGES CXX)

include(CTest)
include(FetchContent)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Header-only JSON parser: robust local configuration without a runtime service.
set(JSON_BuildTests OFF CACHE BOOL "" FORCE)
FetchContent_Declare(json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(json)

add_library(bettabyte_config src/config/settings.cpp src/fish/variety.cpp src/fish/color_presets.cpp src/plants/species.cpp)
target_compile_features(bettabyte_config PUBLIC cxx_std_20)
target_include_directories(bettabyte_config PUBLIC src)
target_link_libraries(bettabyte_config PRIVATE nlohmann_json::nlohmann_json)

option(BETTABYTE_FETCH_RAYLIB "Fetch raylib when it is not installed" ON)
option(BETTABYTE_BUILD_TESTS "Build unit tests" ON)
option(BETTABYTE_GRAPHICS_TESTS "Run optional settings interaction test (requires a display)" OFF)

find_package(raylib 5.5 QUIET)
if(NOT raylib_FOUND AND BETTABYTE_FETCH_RAYLIB)
  # BettaByte uses only raylib's built-in bitmap font. Exclude the unneeded
  # TTF/BDF loaders and font atlas generator (CVE-2025-15533 / CVE-2025-15534).
  set(CUSTOMIZE_BUILD ON CACHE BOOL "Customize bundled raylib" FORCE)
  set(SUPPORT_FILEFORMAT_TTF OFF CACHE BOOL "No external TrueType fonts" FORCE)
  set(SUPPORT_FILEFORMAT_BDF OFF CACHE BOOL "No external BDF fonts" FORCE)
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
  src/core/screensaver.cpp
  src/core/application.h
  src/core/version.h
  src/ui/settings_panel.cpp
  src/ui/color_picker.cpp
  src/ui/clock.cpp
  src/rendering/betta.cpp
  src/rendering/plants.cpp
  src/rendering/capture.cpp
  src/rendering/ascii_renderer.cpp
  src/rendering/ascii_renderer.h
  src/rendering/glyph_atlas.cpp
  src/rendering/glyph_atlas.h
  src/simulation/fish_simulation.cpp
  src/simulation/fish_simulation.h
  src/simulation/vector3.h
)
target_include_directories(bettabyte PRIVATE src)
target_link_libraries(bettabyte PRIVATE raylib bettabyte_config)
if(MSVC)
  target_compile_options(bettabyte PRIVATE /W4 /permissive-)
else()
  target_compile_options(bettabyte PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion)
endif()
if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  # Include winpthread as well: Conda can otherwise supply an incompatible DLL.
  target_link_options(bettabyte PRIVATE -static)
endif()

if(WIN32)
  enable_language(RC)
  configure_file(packaging/windows/app.rc.in generated/app.rc @ONLY)
  target_sources(bettabyte PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated/app.rc")
  set_target_properties(bettabyte PROPERTIES WIN32_EXECUTABLE TRUE)
  target_link_libraries(bettabyte PRIVATE winmm)
endif()

if(BETTABYTE_BUILD_TESTS)
  add_executable(bettabyte_unit_tests
    tests/unit/smoke_tests.cpp
    src/simulation/fish_simulation.cpp
  )
  target_include_directories(bettabyte_unit_tests PRIVATE src)
  target_link_libraries(bettabyte_unit_tests PRIVATE bettabyte_config)
  if(MSVC)
    target_compile_options(bettabyte_unit_tests PRIVATE /W4 /permissive-)
  else()
    target_compile_options(bettabyte_unit_tests PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion)
  endif()
  if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(bettabyte_unit_tests PRIVATE -static)
  endif()
  add_test(NAME bettabyte.unit COMMAND bettabyte_unit_tests)
  add_executable(bettabyte_config_tests tests/unit/config_tests.cpp)
  target_link_libraries(bettabyte_config_tests PRIVATE bettabyte_config)
  if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(bettabyte_config_tests PRIVATE -static)
  endif()
  add_test(NAME bettabyte.config COMMAND bettabyte_config_tests)
  add_executable(bettabyte_appearance_tests tests/unit/appearance_tests.cpp)
  target_compile_definitions(bettabyte_appearance_tests PRIVATE BETTABYTE_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
  target_link_libraries(bettabyte_appearance_tests PRIVATE bettabyte_config)
  if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(bettabyte_appearance_tests PRIVATE -static)
  endif()
  add_test(NAME bettabyte.appearance COMMAND bettabyte_appearance_tests)
  add_executable(bettabyte_behavior_tests tests/unit/behavior_tests.cpp src/simulation/fish_simulation.cpp)
  target_link_libraries(bettabyte_behavior_tests PRIVATE bettabyte_config)
  if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(bettabyte_behavior_tests PRIVATE -static)
  endif()
  if(MSVC)
    target_compile_options(bettabyte_behavior_tests PRIVATE /W4 /permissive-)
  else()
    target_compile_options(bettabyte_behavior_tests PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion)
  endif()
  add_test(NAME bettabyte.behavior COMMAND bettabyte_behavior_tests)
  if(BETTABYTE_GRAPHICS_TESTS)
    add_executable(bettabyte_ui_tests tests/integration/settings_ui_tests.cpp src/ui/settings_panel.cpp src/ui/color_picker.cpp src/ui/clock.cpp)
    target_link_libraries(bettabyte_ui_tests PRIVATE bettabyte_config raylib)
    if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
      target_link_options(bettabyte_ui_tests PRIVATE -static)
    endif()
    add_test(NAME bettabyte.settings-ui COMMAND bettabyte_ui_tests)
    set_tests_properties(bettabyte.settings-ui PROPERTIES SKIP_RETURN_CODE 77)
    add_executable(bettabyte_render_tests tests/integration/appearance_render_tests.cpp
      src/rendering/betta.cpp src/rendering/plants.cpp src/rendering/ascii_renderer.cpp src/rendering/glyph_atlas.cpp)
    target_link_libraries(bettabyte_render_tests PRIVATE bettabyte_config raylib)
    if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
      target_link_options(bettabyte_render_tests PRIVATE -static)
    endif()
    add_test(NAME bettabyte.appearance-render COMMAND bettabyte_render_tests)
    set_tests_properties(bettabyte.appearance-render PROPERTIES SKIP_RETURN_CODE 77 WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
  endif()
endif()

# Keep configuration code under the same diagnostics as the application.
if(MSVC)
  target_compile_options(bettabyte_config PRIVATE /W4 /permissive-)
else()
  target_compile_options(bettabyte_config PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion)
endif()

configure_file(packaging/LivelyInfo.json.in generated/LivelyInfo.json @ONLY)
add_custom_command(TARGET bettabyte POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/Bettabyte.png" "$<TARGET_FILE_DIR:bettabyte>/Bettabyte.png"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_CURRENT_BINARY_DIR}/generated/LivelyInfo.json" "$<TARGET_FILE_DIR:bettabyte>/LivelyInfo.json"
  COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/shaders" "$<TARGET_FILE_DIR:bettabyte>/shaders"
  COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/presets" "$<TARGET_FILE_DIR:bettabyte>/presets")
if(WIN32)
  install(TARGETS bettabyte RUNTIME DESTINATION . COMPONENT Runtime)
  install(FILES "$<TARGET_FILE:bettabyte>" DESTINATION . RENAME BettaByte.scr COMPONENT Runtime)
  install(DIRECTORY presets shaders DESTINATION . COMPONENT Runtime)
  install(FILES Bettabyte.png Bettabyte.ico "${CMAKE_CURRENT_BINARY_DIR}/generated/LivelyInfo.json" DESTINATION . COMPONENT Runtime)
  install(PROGRAMS scripts/start-multimonitor.ps1 DESTINATION . COMPONENT Runtime)
else()
  install(TARGETS bettabyte RUNTIME DESTINATION bin COMPONENT Runtime)
  install(DIRECTORY presets shaders DESTINATION share/bettabyte COMPONENT Runtime)
  install(FILES Bettabyte.png DESTINATION share/bettabyte COMPONENT Runtime)
endif()
install(FILES LICENSE THIRD_PARTY_NOTICES.md DESTINATION share/bettabyte/licenses COMPONENT Runtime)
install(FILES "${json_SOURCE_DIR}/LICENSE.MIT" DESTINATION share/bettabyte/licenses RENAME nlohmann-json-LICENSE.MIT COMPONENT Runtime)
if(EXISTS "${raylib_SOURCE_DIR}/LICENSE")
  install(FILES "${raylib_SOURCE_DIR}/LICENSE" DESTINATION share/bettabyte/licenses RENAME raylib-LICENSE COMPONENT Runtime)
endif()
set(CPACK_PACKAGE_NAME BettaByte)
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_VENDOR "BettaByte contributors")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_FILE_NAME "BettaByte-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}")
set(CPACK_GENERATOR ZIP)
set(CPACK_INSTALL_CMAKE_PROJECTS "${CMAKE_BINARY_DIR};BettaByte;Runtime;/")
set(CPACK_NSIS_DISPLAY_NAME BettaByte)
set(CPACK_NSIS_PACKAGE_NAME BettaByte)
set(CPACK_NSIS_MUI_ICON "${CMAKE_SOURCE_DIR}/Bettabyte.ico")
set(CPACK_NSIS_MUI_UNIICON "${CMAKE_SOURCE_DIR}/Bettabyte.ico")
set(CPACK_NSIS_INSTALLED_ICON_NAME "bettabyte.exe")
set(CPACK_NSIS_EXECUTABLES_DIRECTORY ".")
set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON)
set(CPACK_PACKAGE_EXECUTABLES "bettabyte;BettaByte")
include(CPack)
