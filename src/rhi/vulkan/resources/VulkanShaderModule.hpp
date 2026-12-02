#pragma once

#include <vulkan/vulkan_raii.hpp>

namespace Renderlib::Resource
{

struct VulkanShaderModule
{
    vk::raii::ShaderModule module;
};

} // namespace Renderlib::Resource
