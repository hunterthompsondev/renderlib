#include "VulkanDevice.hpp"

namespace Renderlib::Object
{
Resource::TextureHandle VulkanDevice::CreateTexture(const Desc::TextureDesc &desc)
{
    vk::ImageType type = ToVk(desc.type);
    vk::Format format = ToVk(desc.format);
    vk::ImageUsageFlags usageFlags = ToVk(desc.usageFlags);
    vk::MemoryPropertyFlags memoryPropertyFlags = ToVk(desc.memoryPropertyFlags);

    vk::ImageCreateFlags imageCreateFlags{};
    if (desc.cubeCompatible)
    {
        imageCreateFlags |= vk::ImageCreateFlagBits::eCubeCompatible;
    }

    vk::ImageCreateInfo imageCreateInfo{};
    imageCreateInfo.setFlags(imageCreateFlags)
        .setImageType(type)
        .setFormat(format)
        .setExtent(vk::Extent3D{desc.width, desc.height, desc.depth})
        .setMipLevels(desc.mipLevels)
        .setArrayLayers(desc.arrayLayers)
        .setSamples(vk::SampleCountFlagBits::e1)
        .setTiling(vk::ImageTiling::eOptimal)
        .setUsage(usageFlags)
        .setSharingMode(vk::SharingMode::eExclusive)
        .setInitialLayout(vk::ImageLayout::eUndefined);

    // Create image
    vk::raii::Image image(m_device, imageCreateInfo);

    vk::MemoryRequirements memReqs = image.getMemoryRequirements();
    uint32_t memTypeIdx = FindMemoryType(m_physicalDevice, memReqs.memoryTypeBits, memoryPropertyFlags);

    vk::MemoryAllocateInfo memoryAllocateInfo{};
    memoryAllocateInfo.setAllocationSize(memReqs.size).setMemoryTypeIndex(memTypeIdx);

    // Allocate image memory
    vk::raii::DeviceMemory memory(m_device, memoryAllocateInfo);

    // Bind image memory
    image.bindMemory(*memory, 0);

    return m_texturePool.Create({.image = std::move(image), .memory = std::move(memory)});
}

void VulkanDevice::DestroyTexture(Resource::TextureHandle handle)
{
    m_texturePool.Destroy(handle);
}

Resource::TextureViewHandle VulkanDevice::CreateTextureView(const Desc::TextureViewDesc &desc)
{
    vk::ImageViewType type = ToVk(desc.type);
    vk::Format format = ToVk(desc.format);
    vk::ImageAspectFlags aspectFlags = ToVk(desc.aspectFlags);

    vk::ImageSubresourceRange subresourceRange{};
    subresourceRange.setAspectMask(aspectFlags)
        .setBaseMipLevel(desc.baseMipLevel)
        .setLevelCount(desc.mipLevels)
        .setBaseArrayLayer(desc.baseArrayLayer)
        .setLayerCount(desc.arrayLayers);

    vk::Image image = m_texturePool.Get(desc.sourceTexture)->image;

    vk::ImageViewCreateInfo viewCreateInfo{};
    viewCreateInfo.setImage(image).setViewType(type).setFormat(format).setSubresourceRange(subresourceRange);

    vk::raii::ImageView view(m_device, viewCreateInfo);

    return m_textureViewPool.Create({.view = std::move(view)});
}

void VulkanDevice::DestroyTextureView(Resource::TextureViewHandle handle)
{
    m_textureViewPool.Destroy(handle);
}

} // namespace Renderlib::Object
