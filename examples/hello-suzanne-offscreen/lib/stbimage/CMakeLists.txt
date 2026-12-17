add_library(${PROJECT_NAME}-stbimage INTERFACE 
)

target_compile_definitions(${PROJECT_NAME}-stbimage INTERFACE 
    STB_IMAGE_WRITE_IMPLEMENTATION
)

target_include_directories(${PROJECT_NAME}-stbimage INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

