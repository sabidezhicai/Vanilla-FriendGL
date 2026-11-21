file(GLOB_RECURSE wrapper ${CMAKE_CURRENT_SOURCE_DIR} *.cpp)

add_library(wrapper ${wrapper})

target_link_libraries(wrapper PUBLIC glad)

target_include_directories(wrapper INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})