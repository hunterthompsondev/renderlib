#pragma once

#include <vulkan/vulkan_raii.hpp>

#include <renderlib/descriptors/VulkanCommandBufferDesc.hpp>

namespace Renderlib::Object
{

// Possibly remove encapsulating struct in the future
// Prioritize consistency for now

struct VulkanCommandPool
{
    vk::raii::CommandPool commandPool;
};

struct VulkanCommandBuffer
{
    vk::raii::CommandBuffer commandBuffer;
};

VulkanCommandPool CreateVulkanCommandPool(const Desc::VulkanCommandPoolCreateInfo &info);
VulkanCommandBuffer CreateVulkanCommandBuffer(const Desc::VulkanCommandBufferCreateInfo &info);

}; // namespace Renderlib::Object
