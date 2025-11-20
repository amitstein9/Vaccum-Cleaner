cmake_minimum_required(VERSION 3.22)

project(Simulator)

# Set build type to Debug
#set(CMAKE_BUILD_TYPE Debug)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/..)
include_directories(${CMAKE_SOURCE_DIR})

# Collect source files
file(GLOB LOCAL_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
file(GLOB COMMON_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/../common/src/*.cpp)

# Define executable target
add_executable(myrobot
    ${LOCAL_SOURCES}
    ${COMMON_SOURCES}
)

# Set output directory for executable
set_target_properties(myrobot PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
)


# Set compiler options
target_compile_options(myrobot PRIVATE
    -Wall
    -Wextra
    -Werror
    -pedantic
)

# Add -rdynamic to linker options
target_link_options(myrobot PRIVATE -rdynamic)