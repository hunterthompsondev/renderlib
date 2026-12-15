target_sources(${PROJECT_NAME} PRIVATE
    objects/VulkanInstance.cpp
    objects/VulkanInstanceAdapter.cpp
    objects/VulkanInstanceDevice.cpp
    objects/VulkanDevice.cpp
    objects/VulkanDeviceCommandPool.cpp
    objects/VulkanDeviceCommandBuffer.cpp
    objects/VulkanDeviceQueue.cpp
    objects/VulkanDeviceShaderModule.cpp
    objects/VulkanDeviceBuffer.cpp
    objects/VulkanDeviceDescriptorPool.cpp
    objects/VulkanDeviceDescriptorSetLayout.cpp
    objects/VulkanDeviceDescriptorSet.cpp
    objects/VulkanDevicePipeline.cpp
    objects/VulkanDeviceImage.cpp
    objects/VulkanDeviceRendering.cpp
    objects/VulkanDeviceRecording.cpp
    objects/VulkanDeviceFence.cpp
    objects/VulkanDeviceDynamicRendering.cpp
    objects/VulkanDeviceDrawing.cpp
)

find_package(Vulkan REQUIRED)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Vulkan::Vulkan
)

