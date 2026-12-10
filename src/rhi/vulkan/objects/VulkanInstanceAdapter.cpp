#include "VulkanInstance.hpp"
#include "renderlib/rhi/descriptors/QueueFamilyDesc.hpp"

#include <rhi/vulkan/utils/FromVkEnums.hpp>
#include <rhi/vulkan/utils/FromVkFlags.hpp>
#include <rhi/vulkan/utils/MemoryUtils.hpp>

namespace Renderlib::Object
{

std::vector<Desc::AdapterQueryInfo> VulkanInstance::QueryAdapters()
{
    std::vector<vk::raii::PhysicalDevice> physicalDevices = m_instance.enumeratePhysicalDevices();
    std::vector<Desc::AdapterQueryInfo> adapters;
    adapters.reserve(physicalDevices.size());

    for (const auto &physicalDevice : physicalDevices)
    {
        const vk::PhysicalDeviceProperties props = physicalDevice.getProperties();

        Resource::AdapterHandle handle = m_adapterPool.Create({.physicalDevice = std::move(physicalDevice)});
        Desc::AdapterQueryInfo info = {
            .handle = handle,
            .name = std::string(props.deviceName.begin(), props.deviceName.end()),
            .type = FromVk(props.deviceType),
            .vendorId = props.vendorID,
            .deviceId = props.deviceID,
            .dedicatedVideoMemory = QueryDeviceLocalMemory(physicalDevice),
        };

        adapters.push_back(info);
    }
    return adapters;
};

std::vector<Desc::QueueFamilyQueryInfo> VulkanInstance::QueryQueueFamilies(Resource::AdapterHandle adapter)
{

    vk::PhysicalDevice physicaDevice = m_adapterPool.Get(adapter)->physicalDevice;

    std::vector<vk::QueueFamilyProperties> queueProperties = physicaDevice.getQueueFamilyProperties();
    std::vector<Desc::QueueFamilyQueryInfo> queueFamilies;
    queueFamilies.reserve(queueProperties.size());

    for (uint32_t i = 0; i < queueProperties.size(); i++)
    {
        const auto &props = queueProperties[i];
        Desc::QueueFamilyQueryInfo info = {
            .index = i,
            .flags = FromVk(props.queueFlags),
            .count = props.queueCount,
        };

        queueFamilies.push_back(info);
    }

    return queueFamilies;
}

} // namespace Renderlib::Object
