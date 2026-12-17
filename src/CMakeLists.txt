target_sources(${PROJECT_NAME} PRIVATE
    Renderlib.cpp
    descriptors/VulkanContextDesc.cpp
    objects/VulkanContext.cpp
)

find_package(Vulkan REQUIRED)

target_link_libraries(${PROJECT_NAME}
    PUBLIC 
        Vulkan::Vulkan
)
