add_library(wrapper STATIC checkError.cpp)

target_link_libraries(wrapper PUBLIC glad)