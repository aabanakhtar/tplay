cmake_minimum_required(VERSION 3.22)
project(opengl-physics-sim)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) 

set(DAWN_FETCH_DEPENDENCIES ON)
add_subdirectory(dawn EXCLUDE_FROM_ALL)

add_executable(${PROJECT_NAME} src/main.cpp src/shader_loader.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE webgpu_dawn webgpu_glfw glfw)
