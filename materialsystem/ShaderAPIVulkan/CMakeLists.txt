cmake_minimum_required(VERSION 4.0)
project(ShaderAPIVulkan)
add_library(ShaderAPIVulkan SHARED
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

add_dependencies(ShaderAPIVulkan tier0 tier1 tier2 vstdlib togl bitmap mathlib)
target_link_libraries(ShaderAPIVulkan PRIVATE tier0 tier1 tier2 vstdlib togl bitmap mathlib)

if(NOT WIN32)
    target_sources(ShaderAPIVulkan PRIVATE winutils.cpp)
endif()

if(ANDROID EQUAL 1)
    target_link_libraries(ShaderAPIVulkan PRIVATE ANDROID_SUPPORT)
elseif(WIN32 AND (NOT BUILD_GL))
    target_sources(ShaderAPIVulkan PRIVATE recording.cpp wmi.cpp)
    target_link_libraries(ShaderAPIVulkan PRIVATE d3d9 d3dx9 bzip2)
endif()

target_compile_definitions(ShaderAPIVulkan PRIVATE SHADER_DLL_EXPORT PROTECTED_THINGS_ENABLE)
find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)
target_include_directories(ShaderAPIVulkan PRIVATE ./ ../../public ../../public/tier0 ../../public/tier1 ../../common ../ SDL3::SDL3)

install(TARGETS ShaderAPIVulkan DESTINATION bin)