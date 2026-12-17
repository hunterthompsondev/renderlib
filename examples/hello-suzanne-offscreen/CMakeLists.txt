project(hello-suzanne-offscreen)

add_executable(${PROJECT_NAME}
    src/main.cpp
)

find_package(glm REQUIRED)

target_link_libraries(${PROJECT_NAME}
    PRIVATE 
        glm::glm
        ${PROJECT_NAME}-tinyobj
        ${PROJECT_NAME}-stbimage
        ${CMAKE_PROJECT_NAME}
)

target_compile_definitions(${PROJECT_NAME} PUBLIC 
    GLM_FORCE_DEPTH_ZERO_TO_ONE
)

add_subdirectory(lib/tinyobj)
add_subdirectory(lib/stbimage)
add_subdirectory(resources)
add_dependencies(${PROJECT_NAME} ${PROJECT_NAME}-resources)
