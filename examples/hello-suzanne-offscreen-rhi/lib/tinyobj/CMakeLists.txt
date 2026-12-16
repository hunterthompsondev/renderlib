add_library(tinyobj STATIC
    tiny_obj_c.c
    tobj_tess.c
)

target_compile_definitions(tinyobj PUBLIC 
    TOBJ_ENABLE_FILE_IO
    TINYOBJLOADER_C_ENABLE_FILE_IO
)

target_include_directories(tinyobj PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
