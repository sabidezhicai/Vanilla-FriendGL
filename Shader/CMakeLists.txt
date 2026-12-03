add_library(Shader STATIC Shader.cpp)

target_include_directories(Shader PUBLIC "${PROJECT_SOURCE_DIR}")

target_link_libraries(Shader PUBLIC glad wrapper)