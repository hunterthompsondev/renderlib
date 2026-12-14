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

} // namespace Renderlib::Object
