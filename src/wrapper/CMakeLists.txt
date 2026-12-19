add_library(wrapper STATIC checkError.cpp)

target_link_libraries(wrapper PRIVATE glad)

target_include_directories(wrapper PUBLIC "${PARENT_DIR}")