cmake_minimum_required(VERSION 3.5 FATAL_ERROR)

project(core LANGUAGES CXX)

# Explicit source files list (better for build cache)
set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/base.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/file.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/geometry.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/geometry2d.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/geometry3d.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/matrix.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/quaternion.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/tools.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/transform.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/vector.cpp
)

# add library

add_library(${PROJECT_NAME} STATIC ${SOURCES})

# set target properties
# target_link_libraries(${PROJECT_NAME} INTERFACE cxx_compiler_flags
# )

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Enable precompiled headers for faster compilation
if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.16")
    target_precompile_headers(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include/pch.h
    )
endif()

# Compiler-specific optimizations
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall -Wextra -Wpedantic
        $<$<CONFIG:Release>:-O3 -march=native -flto>
        $<$<CONFIG:Debug>:-O0 -g>
    )
endif()

add_subdirectory(tests)