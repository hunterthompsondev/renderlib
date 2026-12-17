#pragma once

#include <vulkan/vulkan_raii.hpp>

#include <renderlib/descriptors/VulkanImageDesc.hpp>

namespace Renderlib::Object
{

struct VulkanImage
{
    vk::raii::Image image;
    vk::raii::DeviceMemory memory;

    // Cached for view creation
    vk::ImageType type;
    vk::Format format;
    uint32_t layerCount;
};

struct VulkanImageView
{
    vk::raii::ImageView view;
};

VulkanImage CreateVulkanImage(const Desc::VulkanImageCreateInfo &info);
VulkanImageView CreateVulkanImageView(const Desc::VulkanImageViewCreateInfo &info);

} // namespace Renderlib::Object
