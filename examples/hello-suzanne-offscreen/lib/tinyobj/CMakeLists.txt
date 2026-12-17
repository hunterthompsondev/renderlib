add_library(${PROJECT_NAME}-tinyobj STATIC
    tiny_obj_c.c
    tobj_tess.c
)

target_compile_definitions(${PROJECT_NAME}-tinyobj PUBLIC 
    TOBJ_ENABLE_FILE_IO
    TINYOBJLOADER_C_ENABLE_FILE_IO
)

target_include_directories(${PROJECT_NAME}-tinyobj PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
