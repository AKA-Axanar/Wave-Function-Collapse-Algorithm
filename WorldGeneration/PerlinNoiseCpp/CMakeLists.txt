cmake_minimum_required(VERSION 3.20)

project(PerlinNoiseCpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Note: the vcpkg toolchain resolves find_package(raylib) through the port's
# wrapper, which only provides variables (no imported target).
find_package(raylib REQUIRED)

add_executable(PerlinNoiseCpp
	src/main.cpp
	src/Config.h
	src/PerlinNoise.h
	src/PerlinNoise.cpp
	src/World.h
	src/World.cpp
	src/WorldDrawer.h
	src/WorldDrawer.cpp
)

target_include_directories(PerlinNoiseCpp PRIVATE ${RAYLIB_INCLUDE_DIRS})
target_link_libraries(PerlinNoiseCpp PRIVATE ${RAYLIB_LIBRARIES})

# Copy raylib.dll next to the executable so it can be run in place
# (RAYLIB_LIBRARIES is an optimized/debug list; pick the DLL matching the config)
get_filename_component(_raylib_release_dir "${RAYLIB_LIBRARY_RELEASE}" DIRECTORY)
get_filename_component(_raylib_debug_dir "${RAYLIB_LIBRARY_DEBUG}" DIRECTORY)
get_filename_component(RAYLIB_RELEASE_DLL "${_raylib_release_dir}/../bin/raylib.dll" ABSOLUTE)
get_filename_component(RAYLIB_DEBUG_DLL "${_raylib_debug_dir}/../bin/raylib.dll" ABSOLUTE)
add_custom_command(TARGET PerlinNoiseCpp POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different
		"$<$<CONFIG:Debug>:${RAYLIB_DEBUG_DLL}>$<$<NOT:$<CONFIG:Debug>>:${RAYLIB_RELEASE_DLL}>"
		"$<TARGET_FILE_DIR:PerlinNoiseCpp>/raylib.dll"
)

# The spritesheet is loaded with a path relative to the working directory,
# so run the executable from this project folder.