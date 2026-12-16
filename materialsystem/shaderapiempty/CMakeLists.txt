cmake_minimum_required(VERSION 4.0)
project(shaderapiempty)
add_library(shaderapiempty SHARED
        shaderapiempty.cpp
        ../../public/tier0/memoverride.cpp
)

add_dependencies(shaderapiempty tier0 tier1)
target_link_libraries(shaderapiempty PRIVATE tier0 tier1)

target_compile_definitions(shaderapiempty PRIVATE SHADER_DLL_EXPORT PROTECTED_THINGS_ENABLE)
find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)
target_include_directories(shaderapiempty PRIVATE ./ ../../public ../../public/tier0 ../../public/tier1 ../../common ../ SDL3::SDL3)

install(TARGETS shaderapiempty DESTINATION bin)