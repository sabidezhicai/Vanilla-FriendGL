add_library(glfw3 STATIC IMPORTED GLOBAL)
set_target_properties(glfw3 PROPERTIES
                    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/libs/libglfw3.a"
                    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/include"
                    INTERFACE_LINK_LIBRARIES "opengl32"
)