#pragma once

#include <vulkan/vulkan_raii.hpp>

namespace Renderlib::Resource
{

struct VulkanTexture
{
    vk::raii::Image image;
    vk::raii::DeviceMemory memory;
};

struct VulkanTextureView
{
    vk::raii::ImageView view;
};

} // namespace Renderlib::Resource
