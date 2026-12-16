cmake_minimum_required(VERSION 4.0)
project(vgui2)
add_library(vgui2 SHARED
        Bitmap.cpp
        Border.cpp
        ScalableImageBorder.cpp
        ImageBorder.cpp
        fileimage.cpp
        ../../public/filesystem_helpers.cpp
        ../../public/filesystem_init.cpp
        InputWin32.cpp
        LocalizedStringTable.cpp
        MemoryBitmap.cpp
        MessageListener.cpp
        Scheme.cpp
        ../../public/UnicodeFileHelpers.cpp
        vgui.cpp
        vgui_internal.cpp
        vgui_key_translation.cpp
        VPanel.cpp
        VPanelWrapper.cpp
        keyrepeat.cpp
        ../../public/tier0/memoverride.cpp
)

add_compile_definitions(vgui2 PRIVATE DONT_PROTECT_FILEIO_FUNCTIONS=1)
find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)
find_package(Freetype REQUIRED)
include_directories(vgui2 PRIVATE SDL3::SDL3 ./ ../../public ../ ../../public/tier0 ../../public/tier1 ../../common)

add_dependencies(vgui2 tier0 tier1 tier2 tier3 vstdlib vgui_surfacelib)
target_link_libraries(vgui2 PRIVATE tier0 tier1 tier2 tier3 vgui_surfacelib vstdlib Freetype::Freetype SDL3)

if(WIN32)
    target_sources(vgui2 PRIVATE Surface.cpp System.cpp)
else()
    if(APPLE)
        target_link_libraries(vgui2 PRIVATE APPLICATIONSERVICES)
    endif()

    target_sources(vgui2 PRIVATE system_posix.cpp)
endif()

install(TARGETS vgui2 DESTINATION bin)