cmake_minimum_required(VERSION 3.20)
project(SonionClient VERSION 0.1.0 LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "Sonion Client currently targets Windows x64 only.")
endif()

add_library(SonionClient SHARED
  src/dllmain.cpp
  src/client.cpp
)
target_include_directories(SonionClient PRIVATE include)
target_compile_features(SonionClient PRIVATE cxx_std_20)
target_compile_definitions(SonionClient PRIVATE SONION_BUILD_DLL WIN32_LEAN_AND_MEAN NOMINMAX)
set_target_properties(SonionClient PROPERTIES
  OUTPUT_NAME "SonionClient"
  CXX_VISIBILITY_PRESET hidden
  VISIBILITY_INLINES_HIDDEN YES
)
if(MSVC)
  target_compile_options(SonionClient PRIVATE /W4 /permissive- /EHsc)
endif()
