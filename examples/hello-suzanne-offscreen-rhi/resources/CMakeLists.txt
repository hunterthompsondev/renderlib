include(RenderlibShaders)

set(SHADER_OUT ${CMAKE_CURRENT_BINARY_DIR}/shaders)
file(GLOB SHADER_SOURCES CONFIGURE_DEPENDS shaders/*.slang)

renderlib_compile_shaders(${PROJECT_NAME}-resources
    SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/shaders
    OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/shaders)

add_custom_command(
    TARGET ${PROJECT_NAME}-resources POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        ${CMAKE_CURRENT_BINARY_DIR}/models
    COMMENT "Copying assets to build directory..."
)
