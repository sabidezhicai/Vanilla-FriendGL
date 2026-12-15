add_library(Texture STATIC Texture2D.cpp)

target_include_directories(Application PUBLIC "${PARENT_DIR}")

target_link_libraries(Texture PUBLIC glad wrapper stb_image)