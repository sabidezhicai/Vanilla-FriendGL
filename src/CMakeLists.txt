set(PARENT_DIR "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(${EXE_NAME} main.cpp)

add_subdirectory(wrapper)
add_subdirectory(Application)
add_subdirectory(Shader)
add_subdirectory(Texture)