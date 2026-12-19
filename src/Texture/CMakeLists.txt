add_library(Texture STATIC Texture2D.cpp)

target_include_directories(Texture PUBLIC "${PARENT_DIR}")

target_link_libraries(Texture 
    PUBLIC glad
    PRIVATE wrapper stb_image
)