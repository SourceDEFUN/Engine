cmake_minimum_required(VERSION 4.0)
project(shaderapidx9)
add_library(shaderapidx9 SHARED
        colorformatdx8.cpp
        ../../public/filesystem_helpers.cpp
        hardwareconfig.cpp
        meshbase.cpp
        meshdx8.cpp
        shaderdevicebase.cpp
        shaderapibase.cpp
        shaderapidx8.cpp
        shaderdevicedx8.cpp
        shadershadowdx8.cpp
        texturedx8.cpp
        TransitionTable.cpp
        cvballoctracker.cpp
        vertexdecl.cpp
        vertexshaderdx8.cpp
        ../../public/tier0/memoverride.cpp
)

add_dependencies(shaderapidx9 tier0 tier1 tier2 vstdlib bitmap mathlib)
target_link_libraries(shaderapidx9 PRIVATE tier0 tier1 tier2 vstdlib bitmap mathlib SDL3::SDL3)

if(BUILD_GL)
	add_dependencies(shaderapidx9 togl)
	target_link_libraries(shaderapidx9 PRIVATE togl)
else()
	# add_dependencies(shaderapidx9 DXVK)
    target_include_directories(shaderapidx9 PRIVATE /usr/include/wine/windows) # Just for the ddraw.h!
    target_sources(shaderapidx9 PRIVATE "DXVK Specific.cpp")
	target_link_libraries(shaderapidx9 PRIVATE dxvk_d3d9)
endif()

if(NOT WIN32)
    target_sources(shaderapidx9 PRIVATE winutils.cpp)
endif()

if(WIN32 AND (NOT BUILD_GL))
    target_sources(shaderapidx9 PRIVATE recording.cpp wmi.cpp)
    target_link_libraries(shaderapidx9 PRIVATE d3d9 d3dx9 bzip2)
endif()

target_compile_definitions(shaderapidx9 PRIVATE SHADER_DLL_EXPORT PROTECTED_THINGS_ENABLE)
find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)
target_include_directories(shaderapidx9 PRIVATE ./ ../../public ../../public/tier0 ../../public/tier1 ../../common ../ SDL3::SDL3)

install(TARGETS shaderapidx9 DESTINATION bin)