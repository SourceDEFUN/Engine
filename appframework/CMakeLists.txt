cmake_minimum_required(VERSION 4.0)
project(appframework)
add_library(appframework STATIC AppSystemGroup.cpp ../public/filesystem_init.cpp)

include_directories(../public ../public/tier0 ../public/tier1)

if(BUILD_SDL)
    find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)
    target_include_directories(appframework PRIVATE SDL3::SDL3)
    target_sources(appframework PRIVATE sdlmgr.cpp)
endif()

if(WIN32)
    target_sources(appframework PRIVATE VguiMatSysApp.cpp WinApp.cpp)
else()
    target_sources(appframework PRIVATE posixapp.cpp)
    target_link_libraries(appframework PRIVATE dxvk_d3d9)
endif()