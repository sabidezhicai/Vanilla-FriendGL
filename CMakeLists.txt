cmake_minimum_required(VERSION 3.26)


project(OpenGL VERSION 0.0)
set(EXE_NAME GLexe)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)


add_executable(${EXE_NAME} main.cxx glad.c)


target_include_directories(${EXE_NAME} PUBLIC "thirdParty/include")

target_link_directories(${EXE_NAME} PUBLIC "thirdParty/libs")

target_link_libraries(${EXE_NAME} PUBLIC glfw3 opengl32)