#pragma once

#include <vulkan/vulkan_raii.hpp>

namespace Renderlib::Resource
{

struct VulkanQueue
{
    vk::raii::Queue queue;
};

} // namespace Renderlib::Resource
