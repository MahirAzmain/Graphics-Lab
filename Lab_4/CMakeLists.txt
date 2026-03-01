cmake_minimum_required(VERSION 3.10)
project(GraphicsLab)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(OpenGL REQUIRED)

# GLFW settings
set(GLFW_DIR "/opt/homebrew/opt/glfw")
set(GLFW_INCLUDE_DIR "${GLFW_DIR}/include")
set(GLFW_LIB_DIR "${GLFW_DIR}/lib")

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${GLFW_INCLUDE_DIR})

# Add executable
add_executable(graphics_app
    src/main.cpp
    src/stb_image.cpp
    src/glad.c
)

# Link libraries
target_link_libraries(graphics_app
    ${OPENGL_LIBRARIES}
    ${GLFW_LIB_DIR}/libglfw.3.dylib
    "-framework Cocoa"
    "-framework IOKit"
    "-framework CoreFoundation"
    "-framework CoreVideo"
)
