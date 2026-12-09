target_sources(${PROJECT_NAME} PRIVATE
    objects/VulkanInstance.cpp
    objects/VulkanAdapter.cpp
    objects/VulkanDevice.cpp
    objects/VulkanQueueFamily.cpp
    objects/VulkanQueue.cpp
    objects/VulkanCommandPool.cpp
    objects/VulkanCommandBuffer.cpp
    objects/VulkanDeviceShaderModule.cpp
    objects/VulkanDeviceBuffer.cpp
    objects/VulkanDeviceDescriptorPool.cpp
    objects/VulkanDeviceDescriptorSetLayout.cpp
    objects/VulkanDeviceDescriptorSet.cpp
    objects/VulkanDevicePipeline.cpp
    objects/VulkanDeviceImage.cpp
)

find_package(Vulkan REQUIRED)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Vulkan::Vulkan
)

