target_sources(${PROJECT_NAME} PRIVATE
    Renderlib.cpp
    descriptors/VulkanContextDesc.cpp
    descriptors/VulkanCommandBufferDesc.cpp
    descriptors/VulkanImageDesc.cpp
    objects/VulkanContext.cpp
    objects/VulkanCommandBuffer.cpp
    objects/VulkanImage.cpp
)

find_package(Vulkan REQUIRED)

target_link_libraries(${PROJECT_NAME}
    PUBLIC 
        Vulkan::Vulkan
)
