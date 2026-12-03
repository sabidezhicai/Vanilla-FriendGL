cmake_minimum_required(VERSION 3.26)

project(Vanilla-FriendGL VERSION 0.0)
set(EXE_NAME Vanilla-FriendGL)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_subdirectory(src)
add_subdirectory(thirdParty)

add_definitions(-DDEBUG)

target_link_libraries(${EXE_NAME} PRIVATE glfw3 glad wrapper Application Shader)