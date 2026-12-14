#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

Resource::QueueHandle VulkanDevice::CreateQueue(const Desc::QueueCreateInfo &info)
{
    vk::raii::Queue queue(m_device, info.familyIndex, info.queueIndex);

    return m_queuePool.Create({.queue = std::move(queue)});
}

void VulkanDevice::DestroyQueue(Resource::QueueHandle handle)
{
    m_queuePool.Destroy(handle);
}

void VulkanDevice::QueueSubmit(const Desc::QueueSubmitInfo &info)
{
    vk::Queue queue = m_queuePool.Get(info.queue)->queue;
    vk::Fence fence = m_fencePool.Get(info.fence)->fence;

    std::vector<vk::CommandBuffer> buffers;
    buffers.reserve(info.commandBuffers.size());
    for (const auto buffer : info.commandBuffers)
    {
        buffers.push_back(m_commandBufferPool.Get(buffer)->buffer);
    }

    vk::SubmitInfo submitInfo{};
    submitInfo.setCommandBuffers(buffers);

    queue.submit(submitInfo, fence);
}

} // namespace Renderlib::Object
