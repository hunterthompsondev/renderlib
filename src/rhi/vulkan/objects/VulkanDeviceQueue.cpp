#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

Resource::QueueHandle VulkanDevice::CreateQueue(const Desc::QueueCreateInfo &info)
{
    vk::raii::Queue queue(m_device, info.familyIndex, info.queueIndex);

    return m_queuePool.Create({.queue = std::move(queue)});
}

} // namespace Renderlib::Object
