cmake_minimum_required(VERSION 4.0)
project(togl)
add_library(togl SHARED
        linuxwin/glmgrbasics.cpp
        linuxwin/dx9asmtogl2.cpp
        linuxwin/dxabstract.cpp
        linuxwin/glentrypoints.cpp
        linuxwin/glmgr.cpp
        linuxwin/cglmtex.cpp
        linuxwin/cglmfbo.cpp
        linuxwin/cglmprogram.cpp
        linuxwin/cglmbuffer.cpp
        linuxwin/cglmquery.cpp
        linuxwin/asanstubs.cpp
)

target_compile_definitions(togl PUBLIC TOGL_DLL_EXPORT=1)
find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)
target_include_directories(togl PRIVATE ./ ../public ../public/tier0 ../public/tier1 SDL3::SDL3)

add_dependencies(togl tier0 tier1 tier2 vstdlib mathlib)
target_link_libraries(togl PRIVATE tier0 tier1 tier2 vstdlib mathlib SDL3::SDL3)

if(APPLE)
    target_sources(togl PRIVATE linuxwin/glmgrcocoa.mm)
endif()

install(TARGETS togl DESTINATION bin)