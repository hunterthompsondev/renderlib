#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

Resource::BufferHandle VulkanDevice::CreateBuffer(const Desc::BufferDesc &desc)
{
    // Translate flags/enums to Vulkan
    vk::DeviceSize size = desc.size;
    vk::MemoryPropertyFlags memoryPropertyFlags = ToVk(desc.memoryPropertyFlags);
    vk::BufferUsageFlags bufferUsageFlags = ToVk(desc.bufferUsageFlags);

    // Buffer creation
    vk::BufferCreateInfo bufferCreateInfo{};
    bufferCreateInfo.setSize(desc.size)
        .setUsage(ToVk(desc.bufferUsageFlags))
        .setSharingMode(vk::SharingMode::eExclusive);

    vk::raii::Buffer buffer(m_device, bufferCreateInfo);

    vk::MemoryRequirements memoryReqs = buffer.getMemoryRequirements();
    uint32_t memoryIdx = FindMemoryType(m_physicalDevice, memoryReqs.memoryTypeBits, memoryPropertyFlags);
    if (memoryIdx == UINT32_MAX)
    {
        throw std::runtime_error("Invalid buffer memory type");
    }

    // Memory allocation
    vk::MemoryAllocateInfo memoryAllocationInfo{};
    memoryAllocationInfo.setAllocationSize(size).setMemoryTypeIndex(memoryIdx);

    vk::raii::DeviceMemory memory(m_device, memoryAllocationInfo);
    buffer.bindMemory(*memory, 0);

    return m_bufferPool.Create({.buffer = std::move(buffer),
                                .memory = std::move(memory),
                                .size = size,
                                .memoryPropertyFlags = memoryPropertyFlags,
                                .bufferUsageFlags = bufferUsageFlags});
}

void VulkanDevice::DestroyBuffer(Resource::BufferHandle handle)
{
    m_bufferPool.Destroy(handle);
}

} // namespace Renderlib::Object
