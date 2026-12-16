file(GLOB imgui_src "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(imgui STATIC ${imgui_src})

target_link_libraries(imgui PRIVATE glfw3)

target_include_directories(imgui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")