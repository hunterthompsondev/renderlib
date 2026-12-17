#pragma once

#include <cstdint>

// #include <renderlib/objects/VulkanCommandBuffer.hpp>
#include <renderlib/objects/VulkanContext.hpp>

namespace Renderlib::Object
{
struct VulkanCommandPool;
}

namespace Renderlib::Desc
{

struct VulkanCommandPoolCreateInfo
{
    uint32_t familyIndex;
    bool transient;

    const vk::raii::Device *device;

    static VulkanCommandPoolCreateInfo Default(const Object::VulkanContext &context);
};

// Arguably an unnecessary struct but I want to keep things consistent.
struct VulkanCommandBufferCreateInfo
{
    const vk::raii::Device *device;
    const vk::raii::CommandPool *commandPool;

    static VulkanCommandBufferCreateInfo Default(const Object::VulkanContext &context,
                                                 const Object::VulkanCommandPool &commandPool);
};

} // namespace Renderlib::Desc
