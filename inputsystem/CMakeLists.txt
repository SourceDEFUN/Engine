cmake_minimum_required(VERSION 4.0)
project(inputsystem)
add_library(inputsystem SHARED
        inputsystem.cpp
        joystick_sdl.cpp
        touch_sdl.cpp
        key_translation.cpp
        steamcontroller.cpp
        # ../public/tier0/memoverride.cpp
)

add_dependencies(inputsystem tier0 tier1 tier2 vstdlib steam_api)
target_link_libraries(inputsystem PRIVATE tier0 tier1 tier2 vstdlib steam_api)

if(BUILD_SDL)
    add_compile_definitions(USE_SDL=1 VERSION_SAFE_STEAM_API_INTERFACES=1)
    target_link_libraries(inputsystem PRIVATE tier0 tier1 tier2 vstdlib steam_api SDL3)
endif()

add_compile_definitions(NO_STEAM)

if(WIN32)
    target_sources(inputsystem PRIVATE novint.cpp)
endif()

install(TARGETS inputsystem DESTINATION bin)