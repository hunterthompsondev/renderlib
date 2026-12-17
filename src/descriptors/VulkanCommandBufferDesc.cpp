#include <renderlib/descriptors/VulkanCommandBufferDesc.hpp>

namespace Renderlib::Desc
{

VulkanCommandPoolCreateInfo VulkanCommandPoolCreateInfo::Default(const Object::VulkanContext &context)
{
    return {
        .familyIndex = 0,
        .transient = true,
        .context = context,
    };
}

VulkanCommandBufferCreateInfo VulkanCommandBufferCreateInfo::Default(const Object::VulkanContext &context,
                                                                     const Object::VulkanCommandPool &commandPool)
{
    return {
        .context = context,
        .commandPool = commandPool,
    };
}

} // namespace Renderlib::Desc
