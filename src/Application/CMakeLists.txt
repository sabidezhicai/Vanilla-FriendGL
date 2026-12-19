add_library(Application STATIC Application.cpp ImGuiLayer.cpp)

target_link_libraries(Application 
    PUBLIC glfw3 imgui
    PRIVATE glad wrapper     
)

target_include_directories(Application PUBLIC "${PARENT_DIR}")