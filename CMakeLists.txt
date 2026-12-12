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
target_link_libraries(SonionClient PRIVATE user32 gdi32 dwmapi)
set_target_properties(SonionClient PROPERTIES OUTPUT_NAME "SonionClient")
if(MSVC)
  target_compile_options(SonionClient PRIVATE /W4 /permissive- /EHsc)
endif()

add_executable(SonionLauncher src/launcher.cpp)
target_compile_features(SonionLauncher PRIVATE cxx_std_20)
target_compile_definitions(SonionLauncher PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(SonionLauncher PRIVATE shell32)
set_target_properties(SonionLauncher PROPERTIES OUTPUT_NAME "SonionLauncher")
if(MSVC)
  target_compile_options(SonionLauncher PRIVATE /W4 /permissive- /EHsc)
endif()
