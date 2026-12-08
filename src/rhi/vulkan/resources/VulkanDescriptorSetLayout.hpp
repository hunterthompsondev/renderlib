#pragma once

#include <vulkan/vulkan_raii.hpp>

#include <renderlib/rhi/descriptors/BindGroupLayoutDesc.hpp>

namespace Renderlib::Resource
{

struct VulkanDescriptorSetLayout
{
    vk::raii::DescriptorSetLayout layout;
    std::vector<vk::DescriptorSetLayoutBinding> bindings;
};

} // namespace Renderlib::Resource
