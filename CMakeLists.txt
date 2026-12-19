cmake_minimum_required(VERSION 3.26)

project(Vanilla-FriendGL VERSION 0.0)
set(EXE_NAME Vanilla-FriendGL)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_definitions(-DDEBUG)

set(SHADER_PATH "${PROJECT_SOURCE_DIR}/shaders")
set(TEXTURE_PATH "${PROJECT_SOURCE_DIR}/textures")
configure_file(config.h.in config.h)

add_subdirectory(src)
add_subdirectory(thirdParty)

target_include_directories(${EXE_NAME} PUBLIC "${PROJECT_BINARY_DIR}")

target_link_libraries(${EXE_NAME} PRIVATE glfw3 glad wrapper Application Shader Texture stb_image imgui)