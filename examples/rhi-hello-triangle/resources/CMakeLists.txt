include(RenderlibShaders)    # the function from cmake/RenderlibShaders.cmake

set(SHADER_OUT ${CMAKE_CURRENT_BINARY_DIR}/shaders)
file(GLOB SHADER_SOURCES CONFIGURE_DEPENDS shaders/*.slang)

renderlib_compile_shaders(${PROJECT_NAME}-resources
    SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/shaders
    OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/shaders)
