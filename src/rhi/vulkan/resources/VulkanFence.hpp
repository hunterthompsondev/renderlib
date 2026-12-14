#pragma once

#include <vulkan/vulkan_raii.hpp>

namespace Renderlib::Resource
{

struct VulkanFence
{
    vk::raii::Fence fence;
};

} // namespace Renderlib::Resource
