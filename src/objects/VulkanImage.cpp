#include <renderlib/objects/VulkanImage.hpp>

#include <utils/MemoryUtils.hpp>

namespace Renderlib::Object
{

VulkanImage CreateVulkanImage(const Desc::VulkanImageCreateInfo &info)
{
    vk::ImageCreateFlags imageCreateFlags{};

    vk::ImageCreateInfo imageCreateInfo{};
    imageCreateInfo.setFlags(imageCreateFlags)
        .setImageType(info.type)
        .setFormat(info.format)
        .setExtent(vk::Extent3D{info.extent3D[0], info.extent3D[1], info.extent3D[2]})
        .setMipLevels(info.mipLevels)
        .setArrayLayers(info.arrayLayers)
        .setSamples(vk::SampleCountFlagBits::e1)
        .setTiling(vk::ImageTiling::eOptimal)
        .setUsage(info.usageFlags)
        .setSharingMode(vk::SharingMode::eExclusive)
        .setInitialLayout(vk::ImageLayout::eUndefined);

    // Create image
    vk::raii::Image image(*info.device, imageCreateInfo);

    vk::MemoryRequirements memReqs = image.getMemoryRequirements();
    uint32_t memTypeIdx = FindMemoryType(info.physicalDevice, memReqs.memoryTypeBits, info.memoryFlags);

    vk::MemoryAllocateInfo memoryAllocateInfo{};
    memoryAllocateInfo.setAllocationSize(memReqs.size).setMemoryTypeIndex(memTypeIdx);

    // Allocate image memory
    vk::raii::DeviceMemory memory(*info.device, memoryAllocateInfo);

    // Bind image memory
    image.bindMemory(*memory, 0);

    return {
        .image = std::move(image),
        .memory = std::move(memory),
        .type = info.type,
        .format = info.format,
        .layerCount = info.arrayLayers,
    };
}

VulkanImageView CreateVulkanImageView(const Desc::VulkanImageViewCreateInfo &info)
{
    vk::ImageSubresourceRange subresourceRange{};
    subresourceRange.setAspectMask(info.aspectFlags)
        .setBaseMipLevel(info.baseMipLevel)
        .setLevelCount(info.levelCount)
        .setBaseArrayLayer(info.baseArrayLayer)
        .setLayerCount(info.layerCount);

    vk::ImageViewCreateInfo viewCreateInfo{};
    viewCreateInfo.setImage(*info.srcImage)
        .setViewType(info.type)
        .setFormat(info.format)
        .setSubresourceRange(subresourceRange);

    vk::raii::ImageView view(*info.device, viewCreateInfo);

    return {
        .view = std::move(view),
    };
}

} // namespace Renderlib::Object
