#pragma once

#include <vulkan/vulkan_raii.hpp>

namespace Renderlib::Resource
{

struct VulkanCommandPool
{
    vk::raii::CommandPool pool;
};

} // namespace Renderlib::Resource
