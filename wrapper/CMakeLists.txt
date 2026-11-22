add_library(wrapper STATIC checkError.cpp)

target_link_libraries(wrapper PUBLIC glad)

target_include_directories(wrapper PUBLIC "${PROJECT_SOURCE_DIR}")