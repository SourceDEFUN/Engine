cmake_minimum_required(VERSION 4.0)
project(vphysics)

set( CMAKE_CXX_STANDARD 20 )
# set( CMAKE_CXX_STANDARD_REQUIRED ON )
# set( CMAKE_CXX_EXTENSIONS OFF )
set( CMAKE_C_STANDARD 17 )
set( CMAKE_C_STANDARD_REQUIRED ON )
set( CMAKE_POSITION_INDEPENDENT_CODE ON )
# set( CMAKE_EXPORT_COMPILE_COMMANDS ON )

add_library(vphysics SHARED
        box3d_setup.cpp
		conversion.cpp
		create_interface.cpp
		parse_file.cpp
		physics.cpp
		physics_car_system.cpp
		physics_collide.cpp
		physics_collision.cpp
		physics_collision_set.cpp
		physics_constraint.cpp
		physics_constraint_solver.cpp
		physics_controller.cpp
		physics_environment.cpp
		physics_filter_table.cpp
		physics_fluid_controller.cpp
		physics_friction_snapshot.cpp
		physics_motion_controller.cpp
		physics_object.cpp
		physics_object_pair_hash.cpp
		physics_player_controller.cpp
		physics_polyhedron.cpp
		physics_shadow_controller.cpp
		physics_spring.cpp
		physics_surface_props.cpp
		physics_task_pool.cpp
		physics_trace.cpp
		physics_vehicle_controller.cpp
		physics_virtual_mesh.cpp
		vphysics_key_parser.cpp
		vphysics_saverestore.cpp
		compact_builder/compact_surface.cpp
		compact_builder/qhull_build.c
		compact_builder/surface_builder_ledge_soup.cpp
		compact_builder/surface_builder_pointsoup.cpp
		compact_builder/template_polygon.cpp
		../public/tier0/memoverride.cpp
)

find_package( Threads REQUIRED )
target_compile_options(vphysics PRIVATE -U_FORTIFY_SOURCE)
target_include_directories(vphysics PRIVATE ${CMAKE_SOURCE_DIR}/box3d/include ${CMAKE_CURRENT_LIST_DIR}/compact_builder ${CMAKE_CURRENT_LIST_DIR}/qhull)
include(Qhull.cmake)

add_dependencies(vphysics tier0 tier1 box3d::box3d qhull Threads::Threads)
target_link_libraries(vphysics PRIVATE tier0 tier1 box3d::box3d qhull Threads::Threads)

install(TARGETS vphysics DESTINATION bin)