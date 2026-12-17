#include <renderlib/descriptors/VulkanCommandBufferDesc.hpp>

#include <renderlib/objects/VulkanCommandBuffer.hpp>

namespace Renderlib::Desc
{

VulkanCommandPoolCreateInfo VulkanCommandPoolCreateInfo::Default(const Object::VulkanContext &context)
{
    return {
        .familyIndex = 0,
        .transient = true,
        .device = &context.device,
    };
}

VulkanCommandBufferCreateInfo VulkanCommandBufferCreateInfo::Default(const Object::VulkanContext &context,
                                                                     const Object::VulkanCommandPool &commandPool)
{
    return {
        .device = &context.device,
        .commandPool = &commandPool.commandPool,
    };
}

} // namespace Renderlib::Desc
