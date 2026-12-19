add_library(Shader STATIC Shader.cpp)

target_include_directories(Shader PUBLIC "${PARENT_DIR}")

target_link_libraries(Shader PRIVATE glad wrapper)