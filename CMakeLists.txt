cmake_minimum_required(VERSION 4.0)
project(SPH)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED On)
set(CMAKE_EXPORT_COMPILE_COMMANDS On)

find_package(glfw3 REQUIRED)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/vendors/glad/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/vendors)
file(GLOB SOURCE_FILES ${CMAKE_CURRENT_SOURCE_DIR}/vendors/glad/src/gl.c
     src/*.cpp)

file(GLOB IMGUI_SOURCES vendors/imgui/*.cpp)

add_library(imgui STATIC ${IMGUI_SOURCES})
target_include_directories(imgui PUBLIC vendors/imgui)
include_directories(vendors/imgui)

add_executable(${PROJECT_NAME})
target_sources(${PROJECT_NAME} PRIVATE ${SOURCE_FILES})
target_link_libraries(${PROJECT_NAME} PRIVATE glfw imgui)

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/res/models/"
     DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/res/models")

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/res/shaders/"
     DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/res/shaders")

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/res/textures/"
     DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/res/textures")
