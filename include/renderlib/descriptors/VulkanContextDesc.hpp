#pragma once

#include <cstdint>

#include <string>
#include <vector>

#include <vulkan/vulkan_raii.hpp>

namespace Renderlib::Desc
{

struct VulkanContextQueueFamilyCreateInfo
{
    uint32_t familyIndex;
    std::vector<float> priorities;
};

struct VulkanContextCreateInfo
{
    std::vector<const char *> layers;
    std::vector<const char *> extensions;
    bool debugMessengerEnable;

    std::string physicalDeviceUUID;
    std::vector<const char *> deviceExtensions;
    std::vector<VulkanContextQueueFamilyCreateInfo> deviceQueues;

    static VulkanContextCreateInfo DefaultOffscreen(std::string physicalDeviceUUID);
    static VulkanContextCreateInfo DebugOffscreen(std::string physicalDeviceUUID);
};

} // namespace Renderlib::Desc
