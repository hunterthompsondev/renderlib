#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

// std::vector<Desc::QueueFamilyQueryInfo> VulkanDevice::QueryQueueFamilies(Resource::AdapterHandle adapter)
// {
//
//     vk::PhysicalDevice physicaDevice = m_instance->m_adapterPool.Get(adapter)->physicalDevice;
//
//     std::vector<vk::QueueFamilyProperties> queueProperties = physicaDevice.getQueueFamilyProperties();
//     std::vector<Desc::QueueFamilyQueryInfo> queueFamilies;
//     queueFamilies.reserve(queueProperties.size());
//
//     for (const auto &props : queueProperties)
//     {
//         Desc::QueueFamilyQueryInfo info = {
//             .flags = FromVk(props.queueFlags),
//             .count = props.queueCount,
//         };
//
//         queueFamilies.push_back(info);
//     }
//
//     return queueFamilies;
// }

Resource::QueueHandle VulkanDevice::CreateQueue(const Desc::QueueCreateInfo &info)
{
    vk::raii::Queue queue(m_device, info.familyIndex, info.queueIndex);

    return m_queuePool.Create({.queue = std::move(queue)});
}

} // namespace Renderlib::Object
