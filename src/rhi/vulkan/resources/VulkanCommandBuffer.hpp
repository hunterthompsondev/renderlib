#pragma once

#include <vulkan/vulkan_raii.hpp>

namespace Renderlib::Resource
{

struct VulkanCommandBuffer
{
    vk::raii::CommandBuffer buffer;
};

} // namespace Renderlib::Resource
