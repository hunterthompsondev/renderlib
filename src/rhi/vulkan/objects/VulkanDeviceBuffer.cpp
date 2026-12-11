#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

Resource::BufferHandle VulkanDevice::CreateBuffer(const Desc::BufferCreateInfo &info)
{
    // Translate flags/enums to Vulkan
    vk::DeviceSize size = info.size;
    vk::MemoryPropertyFlags memoryPropertyFlags = ToVk(info.memoryPropertyFlags);
    vk::BufferUsageFlags bufferUsageFlags = ToVk(info.bufferUsageFlags);

    // Buffer creation
    vk::BufferCreateInfo bufferCreateInfo{};
    bufferCreateInfo.setSize(info.size)
        .setUsage(ToVk(info.bufferUsageFlags))
        .setSharingMode(vk::SharingMode::eExclusive);

    vk::raii::Buffer buffer(m_device, bufferCreateInfo);

    vk::MemoryRequirements memoryReqs = buffer.getMemoryRequirements();
    uint32_t memoryIdx = FindMemoryType(m_physicalDevice, memoryReqs.memoryTypeBits, memoryPropertyFlags);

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

void *VulkanDevice::Map(Resource::BufferHandle handle)
{
    Resource::VulkanBuffer *buffer = m_bufferPool.Get(handle);
    return buffer->memory.mapMemory(0, buffer->size);
}

void VulkanDevice::Unmap(Resource::BufferHandle handle)
{
    Resource::VulkanBuffer *buffer = m_bufferPool.Get(handle);
    buffer->memory.unmapMemory();
}

void VulkanDevice::Flush(Resource::BufferHandle handle, uint64_t offset, uint64_t size)

{
    Resource::VulkanBuffer *buffer = m_bufferPool.Get(handle);

    vk::MappedMemoryRange range{};
    range.setMemory(buffer->memory).setOffset(offset).setSize(size);

    m_device.flushMappedMemoryRanges(range);
}

void VulkanDevice::Invalidate(Resource::BufferHandle handle, uint64_t offset, uint64_t size)
{
    Resource::VulkanBuffer *buffer = m_bufferPool.Get(handle);

    vk::MappedMemoryRange range{};
    range.setMemory(buffer->memory).setOffset(offset).setSize(size);

    m_device.invalidateMappedMemoryRanges(range);
}

} // namespace Renderlib::Object
