cmake_minimum_required(VERSION 3.22)

project(AlgoDeterministic)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
SET(CMAKE_SHARED_LINKER_FLAGS "-fPIC -shared -fvisibility=hidden -fvisibility-inlines-hidden")

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/..)
include_directories(${CMAKE_SOURCE_DIR})

# Collect source files
file(GLOB COMMON_ALGO_SOURCES ${CMAKE_SOURCE_DIR}/../common_algo/src/*.cpp)
file(GLOB COMMON_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/../common/src/*.cpp)
file(GLOB LOCAL_SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)

# Define shared library target
add_library(_algo_determinitic SHARED
    ${LOCAL_SOURCES}
    ${COMMON_SOURCES}
    ${COMMON_ALGO_SOURCES}
    
)

# Set output directory for shared library
set_target_properties(_algo_determinitic PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../algos_so
)

# Add compiler flags for the shared library
target_compile_options(_algo_determinitic PRIVATE
    -Wall
    -Wextra
    -Werror
    -pedantic
)