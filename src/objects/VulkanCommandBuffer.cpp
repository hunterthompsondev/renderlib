#include <renderlib/objects/VulkanCommandBuffer.hpp>

namespace Renderlib::Object
{

VulkanCommandPool CreateVulkanCommandPool(const Desc::VulkanCommandPoolCreateInfo &info)
{
    vk::CommandPoolCreateFlags flags;
    if (info.transient)
    {
        flags |= vk::CommandPoolCreateFlagBits::eTransient;
    }

    vk::CommandPoolCreateInfo poolCreateInfo;
    poolCreateInfo.setQueueFamilyIndex(info.familyIndex).setFlags(flags);
    vk::raii::CommandPool commandPool(info.context.device, poolCreateInfo);

    return {
        .commandPool = std::move(commandPool),
    };
}

VulkanCommandBuffer CreateVulkanCommandBuffer(const Desc::VulkanCommandBufferCreateInfo &info)
{
    vk::CommandBufferAllocateInfo allocateInfo{};
    allocateInfo.setCommandPool(info.commandPool.commandPool)
        .setLevel(vk::CommandBufferLevel::ePrimary)
        .setCommandBufferCount(1);

    vk::raii::CommandBuffers commandBuffers(info.context.device, allocateInfo);

    return {
        .commandBuffer = std::move(commandBuffers[0]),
    };
}

} // namespace Renderlib::Object
