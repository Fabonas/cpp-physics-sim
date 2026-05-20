cmake_minimum_required(VERSION 3.20)
project(app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to Debug so you get good diagnostics while learning
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Sane warning flags for learning
add_compile_options(-Wall -Wextra -pedantic)

# ---------------------------------------------------------------------------
# Compile EVERY .cpp in this directory into a single executable named 'app'.
# All source files are assumed to belong to the same program.
# ---------------------------------------------------------------------------
file(GLOB SOURCES "*.cpp")

if(NOT SOURCES)
  message(FATAL_ERROR "No .cpp files found in ${CMAKE_CURRENT_SOURCE_DIR}")
endif()

add_executable(app ${SOURCES})

# ---------------------------------------------------------------------------
# Link raylib (must be installed on the system)
# ---------------------------------------------------------------------------
find_package(raylib REQUIRED)
target_link_libraries(app raylib)
