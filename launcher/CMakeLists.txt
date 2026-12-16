cmake_minimum_required(VERSION 4.0)
project(launcher)
add_library(launcher SHARED
        ../public/filesystem_init.cpp
        launcher.cpp
        reslistgenerator.cpp
        # ../public/tier0/memoverride.cpp
)
find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)
include_directories(launcher ./ ../public ../public/tier0 ../public/tier1 ../common SDL3::SDL3)
target_compile_definitions(launcher PRIVATE LAUNCHERONLY)

add_dependencies     (launcher        tier2 tier3 vstdlib steam_api appframework togl)
target_link_libraries(launcher PRIVATE tier2 tier3 vstdlib steam_api appframework SDL3 togl)

if(ANDROID EQUAL 1)
    target_sources(launcher PRIVATE android/main.cpp android/crashhandler.cpp)
    target_include_directories(launcher PRIVATE android/libunwind)
    target_link_libraries(launcher PRIVATE UNWIND)
endif()
if(LINUX)
    target_compile_options(launcher PRIVATE -Wl,--enable-new-dtags -Wl,-z,origin -Wl,-rpath,'$$ORIGIN' -L/usr/lib32 -L/usr/lib)
endif()

install(TARGETS launcher DESTINATION bin)