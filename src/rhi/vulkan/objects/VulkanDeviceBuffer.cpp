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
    memoryAllocationInfo.setAllocationSize(memoryReqs.size).setMemoryTypeIndex(memoryIdx);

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

void VulkanDevice::BindVertexBuffer(const Desc::BindVertexBufferInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;
    vk::Buffer buffer = m_bufferPool.Get(info.buffer)->buffer;

    commandBuffer.bindVertexBuffers(info.binding, buffer, info.offset);
}

void VulkanDevice::BindIndexBuffer(const Desc::BindIndexBufferInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;
    vk::Buffer buffer = m_bufferPool.Get(info.buffer)->buffer;
    vk::IndexType indexType = ToVk(info.indexType);

    commandBuffer.bindIndexBuffer(buffer, info.offset, indexType);
}

} // namespace Renderlib::Object
