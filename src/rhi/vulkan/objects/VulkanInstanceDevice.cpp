#include "VulkanInstance.hpp"

#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

std::unique_ptr<Device> VulkanInstance::CreateDevice(const Desc::DeviceCreateInfo &info)
{
    vk::raii::PhysicalDevice physicalDevice = m_adapterPool.Get(info.adapter)->physicalDevice;

    return std::make_unique<VulkanDevice>(info, *this, physicalDevice);
}

} // namespace Renderlib::Object
