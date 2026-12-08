#pragma once

#include <vector>

#include <vulkan/vulkan_raii.hpp>

namespace Renderlib::Resource
{

struct VulkanPipelineLayout
{
    vk::raii::PipelineLayout layout;

    std::vector<vk::PushConstantRange> pushConstantRanges;
    std::vector<vk::DescriptorSetLayout> descriptorSetLayouts;
};

struct VulkanGraphicsPipeline
{
    vk::raii::Pipeline pipeline;
};

} // namespace Renderlib::Resource
