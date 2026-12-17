#include <renderlib/descriptors/VulkanImageDesc.hpp>

#include <renderlib/objects/VulkanImage.hpp>

vk::ImageViewType ViewTypeFromType(vk::ImageType type, uint32_t layerCount)
{
    switch (type)
    {
    case vk::ImageType::e1D:
        return layerCount > 1 ? vk::ImageViewType::e1DArray : vk::ImageViewType::e1D;
    case vk::ImageType::e3D:
        return vk::ImageViewType::e3D;
    default:
        return layerCount > 1 ? vk::ImageViewType::e2DArray : vk::ImageViewType::e2D;
    }
}

vk::ImageAspectFlags AspectFromFormat(vk::Format format)
{
    switch (format)
    {
    case vk::Format::eD16Unorm:
    case vk::Format::eX8D24UnormPack32:
    case vk::Format::eD32Sfloat:
        return vk::ImageAspectFlagBits::eDepth;

    case vk::Format::eS8Uint:
        return vk::ImageAspectFlagBits::eStencil;

    case vk::Format::eD16UnormS8Uint:
    case vk::Format::eD24UnormS8Uint:
    case vk::Format::eD32SfloatS8Uint:
        return vk::ImageAspectFlagBits::eDepth | vk::ImageAspectFlagBits::eStencil;

    default:
        return vk::ImageAspectFlagBits::eColor;
    }
}

namespace Renderlib::Desc
{

VulkanImageCreateInfo VulkanImageCreateInfo::RenderTarget(const Object::VulkanContext &context,
                                                          std::array<uint32_t, 2> extent)
{
    return {
        .extent3D = {extent[0], extent[1], 1},
        .type = vk::ImageType::e2D,
        .format = vk::Format::eR8G8B8A8Srgb,
        .usageFlags = vk::ImageUsageFlagBits::eColorAttachment | vk::ImageUsageFlagBits::eTransferSrc,
        .memoryFlags = vk::MemoryPropertyFlagBits::eDeviceLocal,
        .mipLevels = 1,
        .arrayLayers = 1,
        .device = &context.device,
        .physicalDevice = &context.physicalDevice,
    };
}

VulkanImageCreateInfo VulkanImageCreateInfo::RenderTargetDepth(const Object::VulkanContext &context,
                                                               std::array<uint32_t, 2> extent)
{
    return {
        .extent3D = {extent[0], extent[1], 1},
        .type = vk::ImageType::e2D,
        .format = vk::Format::eD32Sfloat,
        .usageFlags = vk::ImageUsageFlagBits::eDepthStencilAttachment,
        .memoryFlags = vk::MemoryPropertyFlagBits::eDeviceLocal,
        .mipLevels = 1,
        .arrayLayers = 1,
        .device = &context.device,
        .physicalDevice = &context.physicalDevice,
    };
}

VulkanImageViewCreateInfo VulkanImageViewCreateInfo::FromImage(const Object::VulkanContext &context,
                                                               const Object::VulkanImage &image)
{
    return {
        .type = ViewTypeFromType(image.type, image.layerCount),
        .format = image.format,
        .aspectFlags = AspectFromFormat(image.format),
        .baseMipLevel = 0,
        .levelCount = VK_REMAINING_MIP_LEVELS,
        .baseArrayLayer = 0,
        .layerCount = VK_REMAINING_ARRAY_LAYERS,
        .device = &context.device,
        .srcImage = &image.image,
    };
}

} // namespace Renderlib::Desc
