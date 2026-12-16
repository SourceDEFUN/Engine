cmake_minimum_required(VERSION 4.0)
project(scenefilecache)
add_library(scenefilecache SHARED
        SceneFileCache.cpp
        # ../public/tier0/memoverride.cpp
)

target_include_directories(scenefilecache PRIVATE ../game/shared)
add_compile_definitions(_WINDOWS=1 PROTECTED_THINGS_ENABLE) # what

add_dependencies(scenefilecache tier0 tier1)
target_link_libraries(scenefilecache PRIVATE tier0 tier1)

if(ANDROID EQUAL 1)
    target_link_libraries(scenefilecache PRIVATE ANDROID_SUPPORT)
endif()

install(TARGETS scenefilecache DESTINATION bin)