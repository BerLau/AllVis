cmake_minimum_required(VERSION 3.10)

project(gui LANGUAGES CXX C)


include_directories(${OpenEXR_INCLUDE_DIRS})

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

# set shader directory
set(SHADER_DIR ${SRC_DIR}/shaders)

#set font directory
set(FONT_DIR ${SRC_DIR}/fonts)

# set texture directory
set(TEXTURE_DIR ${SRC_DIR}/textures)

# set the destination directories

set(SHADER_DEST_DIR ${CMAKE_CURRENT_BINARY_DIR}/shaders)
set(FONT_DEST_DIR ${CMAKE_CURRENT_BINARY_DIR}/fonts)
set(TEXTURE_DEST_DIR ${CMAKE_CURRENT_BINARY_DIR}/textures)

# Explicit source files list (better for build cache and faster compilation)
set(SOURCES
    ${SRC_DIR}/appliation.cpp
    ${SRC_DIR}/application.h
    ${SRC_DIR}/camera.cpp
    ${SRC_DIR}/camera.h
    ${SRC_DIR}/config.h
    ${SRC_DIR}/fbo.cpp
    ${SRC_DIR}/fbo.h
    ${SRC_DIR}/imgui_widget.cpp
    ${SRC_DIR}/imgui_widget.h
    ${SRC_DIR}/light.cpp
    ${SRC_DIR}/light.h
    ${SRC_DIR}/main.cpp
    ${SRC_DIR}/material.cpp
    ${SRC_DIR}/material.h
    ${SRC_DIR}/mesh.cpp
    ${SRC_DIR}/mesh.h
    ${SRC_DIR}/models.cpp
    ${SRC_DIR}/models.h
    ${SRC_DIR}/sampler.h
    ${SRC_DIR}/scene.cpp
    ${SRC_DIR}/scene.h
    ${SRC_DIR}/shader.cpp
    ${SRC_DIR}/shader.h
    ${SRC_DIR}/text_render.cpp
    ${SRC_DIR}/text_render.h
    ${SRC_DIR}/texture.cpp
    ${SRC_DIR}/texture.h
    ${SRC_DIR}/ui_log.h
    ${SRC_DIR}/shader_cache.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/shader_cache.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/texture_pool.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/performance_monitor.h
)

# Large ImGuiFileDialog compiled separately for better build performance
set(IMGUI_FILE_DIALOG_SOURCES
    ${SRC_DIR}/ImGuiFileDialog.cpp
    ${SRC_DIR}/ImGuiFileDialog.h
)

# Create a separate library for ImGuiFileDialog to improve build times
add_library(imgui_file_dialog STATIC ${IMGUI_FILE_DIALOG_SOURCES})
target_include_directories(imgui_file_dialog PUBLIC ${SRC_DIR})
target_link_libraries(imgui_file_dialog PRIVATE imgui)

set(EXE_NAME ${PROJECT_NAME})
set(LIB_NAME ${PROJECT_NAME}lib)

# create executable
add_executable(${EXE_NAME} ${SOURCES})

# create library
add_library( ${LIB_NAME} STATIC ${SOURCES} )

# print ${OpenEXR_LIBRARIES}
message(STATUS "OpenEXR_LIBRARIES: ${OpenEXR_LIBRARIES}")
#link libraries
target_link_libraries(${EXE_NAME} PRIVATE 
glad 
glfw 
imgui 
imgui_file_dialog
core 
freetype
stb_image
tiff
)

target_link_libraries(${LIB_NAME} PRIVATE
glad
glfw
imgui
imgui_file_dialog
core
freetype
stb_image
tiff
)

target_include_directories(${LIB_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Optimization flags for GUI components
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    # Enable aggressive optimizations
    target_compile_options(${EXE_NAME} PRIVATE
        -O3 -march=native -flto -ffast-math
        -DNDEBUG
    )
    target_compile_options(${LIB_NAME} PRIVATE
        -O3 -march=native -flto -ffast-math
        -DNDEBUG
    )
    
    # Enable link-time optimization
    set_property(TARGET ${EXE_NAME} PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
    set_property(TARGET ${LIB_NAME} PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
    
    # Strip symbols for smaller binary size
    target_link_options(${EXE_NAME} PRIVATE -s)
endif()

# Enable precompiled headers for GUI if CMake supports it
if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.16")
    target_precompile_headers(${LIB_NAME} PRIVATE
        <iostream>
        <memory>
        <vector>
        <string>
        <glad/glad.h>
        <GLFW/glfw3.h>
        <imgui.h>
    )
    target_precompile_headers(${EXE_NAME} REUSE_FROM ${LIB_NAME})
endif()

# # copy shaders to build directory
# file(COPY ${SHADER_DIR} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
# file(COPY ${FONT_DIR} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
# file(COPY ${TEXTURE_DIR} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# # copy imgui.ini to build directory
# file(COPY ${SRC_DIR}/default.layout DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
# file(COPY ${SRC_DIR}/default.ini DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

file(GLOB_RECURSE LAYOUT_FILES RELATIVE ${SRC_DIR} ${SRC_DIR}/*.layout )
file(GLOB_RECURSE INI_FILES RELATIVE ${SRC_DIR} ${SRC_DIR}/*.ini )

file(GLOB_RECURSE SHADER_FILES RELATIVE ${SHADER_DIR} ${SHADER_DIR}/* )
file(GLOB_RECURSE FONT_FILES RELATIVE ${FONT_DIR} ${FONT_DIR}/* )
file(GLOB_RECURSE TEXTURE_FILES RELATIVE ${TEXTURE_DIR} ${TEXTURE_DIR}/* )



foreach( LAYOUT_FILE ${LAYOUT_FILES} )
    configure_file( ${SRC_DIR}/${LAYOUT_FILE} ${CMAKE_CURRENT_BINARY_DIR}/${LAYOUT_FILE} COPYONLY )
endforeach()

foreach( INI_FILE ${INI_FILES} )
    configure_file( ${SRC_DIR}/${INI_FILE} ${CMAKE_CURRENT_BINARY_DIR}/${INI_FILE} COPYONLY )
endforeach()

foreach( SHADER_FILE ${SHADER_FILES} )
    configure_file( ${SHADER_DIR}/${SHADER_FILE} ${SHADER_DEST_DIR}/${SHADER_FILE} COPYONLY )
endforeach()

foreach( FONT_FILE ${FONT_FILES} )
    configure_file( ${FONT_DIR}/${FONT_FILE} ${FONT_DEST_DIR}/${FONT_FILE} COPYONLY )
endforeach()

foreach( TEXTURE_FILE ${TEXTURE_FILES} )
    configure_file( ${TEXTURE_DIR}/${TEXTURE_FILE} ${TEXTURE_DEST_DIR}/${TEXTURE_FILE} COPYONLY )
endforeach()

configure_file( ${SRC_DIR}/icon.png ${CMAKE_CURRENT_BINARY_DIR}/icon.png COPYONLY )



# Add more lines for other resource types as needed


add_subdirectory(tests)



