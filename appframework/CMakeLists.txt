cmake_minimum_required(VERSION 4.0)
project(appframework)
add_library(appframework STATIC AppSystemGroup.cpp ../public/filesystem_init.cpp)

include_directories(../public ../public/tier0 ../public/tier1)

if(BUILD_SDL)
    find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)
    target_include_directories(appframework PRIVATE SDL3::SDL3)
    target_sources(appframework PRIVATE sdlmgr.cpp)
endif()

if(APPLE AND BUILD_GL)
    target_sources(appframework PRIVATE glmrendererinfo_osx.mm)
    target_link_libraries(appframework PRIVATE FOUNDATION APPKIT IOKIT)
endif()

if(WIN32)
    target_sources(appframework PRIVATE VguiMatSysApp.cpp WinApp.cpp)
else()
    target_sources(appframework PRIVATE posixapp.cpp)
    target_compile_definitions(appframework PRIVATE DX_TO_GL_ABSTRACTION)
    target_link_libraries(appframework PRIVATE togl)
endif()