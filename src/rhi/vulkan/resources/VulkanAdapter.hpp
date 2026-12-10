#pragma once

#include <vulkan/vulkan_raii.hpp>

namespace Renderlib::Resource
{

struct VulkanAdapter
{
    vk::raii::PhysicalDevice physicalDevice;
};

} // namespace Renderlib::Resource
