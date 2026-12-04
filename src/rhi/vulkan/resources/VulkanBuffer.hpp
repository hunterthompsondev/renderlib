#pragma once

#include <vulkan/vulkan_raii.hpp>

namespace Renderlib::Resource
{

struct VulkanBuffer
{
    vk::raii::Buffer buffer;
    vk::raii::DeviceMemory memory;

    vk::DeviceSize size;
    vk::MemoryPropertyFlags memoryPropertyFlags;
    vk::BufferUsageFlags bufferUsageFlags;
};

} // namespace Renderlib::Resource
