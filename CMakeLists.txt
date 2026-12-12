cmake_minimum_required(VERSION 3.20)
project(SonionClient VERSION 0.1.0 LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "Sonion Client currently targets Windows x64 only.")
endif()

set(SONION_BEDROCK_VERSION "1.26.70" CACHE STRING "Minecraft Bedrock version targeted by Sonion")
message(STATUS "Sonion target: Minecraft Bedrock ${SONION_BEDROCK_VERSION}")

add_library(SonionClient SHARED
  src/dllmain.cpp
  src/client.cpp
  src/boat_fly.cpp
)
target_include_directories(SonionClient PRIVATE include)
target_compile_features(SonionClient PRIVATE cxx_std_20)
target_compile_definitions(SonionClient PRIVATE SONION_BUILD_DLL WIN32_LEAN_AND_MEAN NOMINMAX SONION_BEDROCK_VERSION="${SONION_BEDROCK_VERSION}")
target_link_libraries(SonionClient PRIVATE user32 gdi32 dwmapi)
set_target_properties(SonionClient PROPERTIES OUTPUT_NAME "SonionClient")
if(MSVC)
  target_compile_options(SonionClient PRIVATE /W4 /permissive- /EHsc)
endif()

# Standalone desktop overlay so the menu and global hotkey work without DLL injection.
add_executable(SonionOverlay WIN32
  src/overlay_main.cpp
  src/client.cpp
)
target_include_directories(SonionOverlay PRIVATE include)
target_compile_features(SonionOverlay PRIVATE cxx_std_20)
target_compile_definitions(SonionOverlay PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX SONION_BEDROCK_VERSION="${SONION_BEDROCK_VERSION}")
target_link_libraries(SonionOverlay PRIVATE user32 gdi32 dwmapi)
set_target_properties(SonionOverlay PROPERTIES OUTPUT_NAME "SonionOverlay")
if(MSVC)
  target_compile_options(SonionOverlay PRIVATE /W4 /permissive- /EHsc)
endif()

add_executable(SonionLauncher src/launcher.cpp)
target_compile_features(SonionLauncher PRIVATE cxx_std_20)
target_compile_definitions(SonionLauncher PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX SONION_BEDROCK_VERSION="${SONION_BEDROCK_VERSION}")
target_link_libraries(SonionLauncher PRIVATE shell32)
set_target_properties(SonionLauncher PROPERTIES OUTPUT_NAME "SonionLauncher")
if(MSVC)
  target_compile_options(SonionLauncher PRIVATE /W4 /permissive- /EHsc)
endif()
