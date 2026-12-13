cmake_minimum_required(VERSION 3.20)

project(WaveFunctionCollapseCpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Note: the vcpkg toolchain resolves find_package(raylib) through the port's
# wrapper, which only provides variables (no imported target).
find_package(raylib REQUIRED)

add_executable(WaveFunctionCollapseCpp
	src/main.cpp
	src/Config.h
	src/Stack.h
	src/Tile.h
	src/Tile.cpp
	src/World.h
	src/World.cpp
	src/DrawWorld.h
	src/DrawWorld.cpp
)

target_include_directories(WaveFunctionCollapseCpp PRIVATE ${RAYLIB_INCLUDE_DIRS})
target_link_libraries(WaveFunctionCollapseCpp PRIVATE ${RAYLIB_LIBRARIES})

# Copy raylib.dll next to the executable so it can be run in place
# (RAYLIB_LIBRARIES is an optimized/debug list; pick the DLL matching the config)
get_filename_component(_raylib_release_dir "${RAYLIB_LIBRARY_RELEASE}" DIRECTORY)
get_filename_component(_raylib_debug_dir "${RAYLIB_LIBRARY_DEBUG}" DIRECTORY)
get_filename_component(RAYLIB_RELEASE_DLL "${_raylib_release_dir}/../bin/raylib.dll" ABSOLUTE)
get_filename_component(RAYLIB_DEBUG_DLL "${_raylib_debug_dir}/../bin/raylib.dll" ABSOLUTE)
add_custom_command(TARGET WaveFunctionCollapseCpp POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different
		"$<$<CONFIG:Debug>:${RAYLIB_DEBUG_DLL}>$<$<NOT:$<CONFIG:Debug>>:${RAYLIB_RELEASE_DLL}>"
		"$<TARGET_FILE_DIR:WaveFunctionCollapseCpp>/raylib.dll"
)

# The spritesheet is loaded with a path relative to the working directory,
# so run the executable from this project folder.