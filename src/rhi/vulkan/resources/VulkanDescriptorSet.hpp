#pragma once

#include <vulkan/vulkan_raii.hpp>

#include <renderlib/rhi/resources/ResourceDefs.hpp>

namespace Renderlib::Resource
{

struct VulkanDescriptorSet
{
    vk::raii::DescriptorSet set;

    vk::DescriptorSetLayout layout;
    vk::DescriptorPool pool;
};

} // namespace Renderlib::Resource
