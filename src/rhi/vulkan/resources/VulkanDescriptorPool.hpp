#pragma once

#include <vulkan/vulkan_raii.hpp>

namespace Renderlib::Resource
{

struct VulkanDescriptorPool
{
    vk::raii::DescriptorPool pool;
};

} // namespace Renderlib::Resource
