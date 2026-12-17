#include <renderlib/descriptors/VulkanContextDesc.hpp>

namespace Renderlib::Desc
{

VulkanContextCreateInfo VulkanContextCreateInfo::DefaultOffscreen(std::string physicalDeviceUUID)
{
    return {
        .layers = {},
        .extensions = {},
        .debugMessengerEnable = false,
        .physicalDeviceUUID = physicalDeviceUUID,
        .deviceExtensions = {},
        .deviceQueues =
            {
                {
                    .familyIndex = 0,
                    .priorities = {0.5f},
                },
            },
    };
}

VulkanContextCreateInfo VulkanContextCreateInfo::DebugOffscreen(std::string physicalDeviceUUID)
{
    return {
        .layers = {"VK_LAYER_KHRONOS_validation"},
        .extensions = {vk::EXTDebugUtilsExtensionName},
        .debugMessengerEnable = true,
        .physicalDeviceUUID = physicalDeviceUUID,
        .deviceExtensions = {},
        .deviceQueues =
            {
                {
                    .familyIndex = 0,
                    .priorities = {0.5f},
                },
            },
    };
}

} // namespace Renderlib::Desc
