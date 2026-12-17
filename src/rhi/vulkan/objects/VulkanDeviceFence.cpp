#include "VulkanDevice.hpp"

namespace Renderlib::Object
{
Resource::FenceHandle VulkanDevice::CreateFence(const Desc::FenceCreateInfo &info)
{
    vk::FenceCreateFlags createFlags;
    if (info.startSignaled)
    {
        createFlags |= vk::FenceCreateFlagBits::eSignaled;
    }

    vk::FenceCreateInfo fenceCreateInfo{};
    fenceCreateInfo.setFlags(createFlags);

    vk::raii::Fence fence(m_device, fenceCreateInfo);

    return m_fencePool.Create({.fence = std::move(fence)});
}

void VulkanDevice::DestroyFence(Resource::FenceHandle handle)
{
    m_fencePool.Destroy(handle);
}

void VulkanDevice::FenceWait(const Desc::FenceWaitInfo &info)
{
    std::vector<vk::Fence> vkFences;
    vkFences.reserve(info.fences.size());
    for (const auto fence : info.fences)
    {
        vkFences.push_back(m_fencePool.Get(fence)->fence);
    }

    // TODO: Handle errors
    vk::Result result = m_device.waitForFences(vkFences, info.waitForAll, info.timeout);
}

void VulkanDevice::ResetFence(Resource::FenceHandle handle)
{
    vk::Fence fence = m_fencePool.Get(handle)->fence;

    m_device.resetFences({fence});
};

} // namespace Renderlib::Object
