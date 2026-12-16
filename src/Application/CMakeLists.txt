add_library(Application STATIC Application.cpp GUI.cpp)

target_link_libraries(Application PUBLIC glfw3 glad wrapper)

target_include_directories(Application PUBLIC "${PARENT_DIR}")