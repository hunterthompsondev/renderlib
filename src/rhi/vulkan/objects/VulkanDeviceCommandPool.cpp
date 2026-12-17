#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

Resource::CommandPoolHandle VulkanDevice::CreateCommandPool(const Desc::CommandPoolCreateInfo &info)
{
    vk::CommandPoolCreateFlags flags;
    if (info.transient)
    {
        flags |= vk::CommandPoolCreateFlagBits::eTransient;
    }

    vk::CommandPoolCreateInfo poolCreateInfo;
    poolCreateInfo.setQueueFamilyIndex(info.familyIndex).setFlags(flags);
    vk::raii::CommandPool pool(m_device, poolCreateInfo);

    return m_commandPoolPool.Create({.pool = std::move(pool)});
}
void VulkanDevice::DestroyCommandPool(Resource::CommandPoolHandle handle)
{
    m_commandPoolPool.Destroy(handle);
}

void VulkanDevice::ResetCommandPool(Resource::CommandPoolHandle handle)
{
    vk::raii::CommandPool *commandPool = &m_commandPoolPool.Get(handle)->pool;

    commandPool->reset();
}

} // namespace Renderlib::Object
