cmake_minimum_required(VERSION 3.20)
project(SonionClient VERSION 0.1.0 LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "Sonion Client currently targets Windows x64 only.")
endif()

set(SONION_BEDROCK_VERSION "1.26.70" CACHE STRING "Minecraft Bedrock version targeted by Sonion")
message(STATUS "Sonion target: Minecraft Bedrock ${SONION_BEDROCK_VERSION}")

# Sonion is an in-process DLL. No desktop overlay or launcher executable is built.
add_library(SonionClient SHARED
  src/dllmain.cpp
  src/client.cpp
  src/log.cpp
  src/renderer_probe.cpp
  src/ui_render_bridge.cpp
  src/boat_fly.cpp
)
target_include_directories(SonionClient PRIVATE include)
target_compile_features(SonionClient PRIVATE cxx_std_20)
target_compile_definitions(SonionClient PRIVATE SONION_BUILD_DLL WIN32_LEAN_AND_MEAN NOMINMAX SONION_BEDROCK_VERSION="${SONION_BEDROCK_VERSION}")
target_link_libraries(SonionClient PRIVATE user32 gdi32)
set_target_properties(SonionClient PROPERTIES OUTPUT_NAME "SonionClient")
if(MSVC)
  target_compile_options(SonionClient PRIVATE /W4 /permissive- /EHsc)
endif()
