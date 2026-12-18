cmake_minimum_required(VERSION 4.0)
project(launcher_main)
add_executable(SourceDEFUN main.cpp)

target_include_directories(SourceDEFUN PRIVATE ../public)

if(WIN32)
    target_sources(SourceDEFUN PRIVATE launcher_main.rc)
else ()
    target_link_libraries(SourceDEFUN PRIVATE dl)
endif()

install(TARGETS SourceDEFUN DESTINATION .)