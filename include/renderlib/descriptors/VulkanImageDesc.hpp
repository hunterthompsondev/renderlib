#pragma once

#include <renderlib/objects/VulkanContext.hpp>

namespace Renderlib::Object
{
struct VulkanImage;
}

namespace Renderlib::Desc
{

struct VulkanImageCreateInfo
{
    std::array<uint32_t, 3> extent3D;
    vk::ImageType type;
    vk::Format format;
    vk::ImageUsageFlags usageFlags;
    vk::MemoryPropertyFlags memoryFlags;
    uint32_t mipLevels;
    uint32_t arrayLayers;

    const vk::raii::Device *device;
    const vk::raii::PhysicalDevice *physicalDevice;

    static VulkanImageCreateInfo RenderTarget(const Object::VulkanContext &context, std::array<uint32_t, 2> extent);
    static VulkanImageCreateInfo RenderTargetDepth(const Object::VulkanContext &context,
                                                   std::array<uint32_t, 2> extent);
};

struct VulkanImageViewCreateInfo
{
    vk::ImageViewType type;
    vk::Format format;
    vk::ImageAspectFlags aspectFlags;
    uint32_t baseMipLevel;
    uint32_t levelCount;
    uint32_t baseArrayLayer;
    uint32_t layerCount;

    const vk::raii::Device *device;
    const vk::raii::Image *srcImage;

    static VulkanImageViewCreateInfo FromImage(const Object::VulkanContext &context, const Object::VulkanImage &image);
};

} // namespace Renderlib::Desc
