project(rhi-hello-triangle)

add_executable(${PROJECT_NAME}
    src/main.cpp
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE 
        ${CMAKE_PROJECT_NAME}
)

add_subdirectory(resources)
# add_dependencies(example example_resources)
add_dependencies(${PROJECT_NAME} ${PROJECT_NAME}-resources)
