#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

Resource::CommandBufferHandle VulkanDevice::CreateCommandBuffer(const Desc::CommandBufferCreateInfo &info)
{
    vk::CommandPool pool = m_commandPoolPool.Get(info.pool)->pool;

    vk::CommandBufferAllocateInfo allocateInfo{};
    allocateInfo.setCommandPool(pool).setLevel(vk::CommandBufferLevel::ePrimary).setCommandBufferCount(1);

    vk::raii::CommandBuffers commandBuffers(m_device, allocateInfo);

    return m_commandBufferPool.Create({.buffer = std::move(commandBuffers[0])});
}

} // namespace Renderlib::Object
