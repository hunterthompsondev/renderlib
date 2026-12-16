add_library(stbimage INTERFACE 
)

target_compile_definitions(stbimage INTERFACE 
    STB_IMAGE_WRITE_IMPLEMENTATION
)

target_include_directories(stbimage INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

