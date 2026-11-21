cmake_minimum_required(VERSION 3.26)

project(OpenGL VERSION 0.0)
set(EXE_NAME GLexe)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_definitions(-DDEBUG)

add_library(glad glad.c)
target_include_directories(glad PUBLIC ${PROJECT_SOURCE_DIR}/thirdParty/include)

add_library(glfw3 STATIC IMPORTED)
set_target_properties(glfw3 PROPERTIES
                    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/thirdParty/libs/libglfw3.a"
                    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/thirdParty/include"
)

add_subdirectory(wrapper)

add_executable(${EXE_NAME} main.cpp)

target_link_libraries(${EXE_NAME} PUBLIC glfw3 glad opengl32 wrapper)