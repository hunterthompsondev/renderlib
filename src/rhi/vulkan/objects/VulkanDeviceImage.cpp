#include "VulkanDevice.hpp"
#include "vulkan/vulkan.hpp"

namespace Renderlib::Object
{
Resource::TextureHandle VulkanDevice::CreateTexture(const Desc::TextureCreateInfo &info)
{
    vk::ImageType type = ToVk(info.type);
    vk::Format format = ToVk(info.format);
    vk::ImageUsageFlags usageFlags = ToVk(info.usageFlags);
    vk::MemoryPropertyFlags memoryPropertyFlags = ToVk(info.memoryPropertyFlags);

    vk::ImageCreateFlags imageCreateFlags{};
    if (info.cubeCompatible)
    {
        imageCreateFlags |= vk::ImageCreateFlagBits::eCubeCompatible;
    }

    vk::ImageCreateInfo imageCreateInfo{};
    imageCreateInfo.setFlags(imageCreateFlags)
        .setImageType(type)
        .setFormat(format)
        .setExtent(vk::Extent3D{info.extent3D[0], info.extent3D[1], info.extent3D[2]})
        .setMipLevels(info.mipLevels)
        .setArrayLayers(info.arrayLayers)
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

Resource::TextureViewHandle VulkanDevice::CreateTextureView(const Desc::TextureViewCreateInfo &info)
{
    vk::ImageViewType type = ToVk(info.type);
    vk::Format format = ToVk(info.format);
    vk::ImageAspectFlags aspectFlags = ToVk(info.aspectFlags);

    vk::ImageSubresourceRange subresourceRange{};
    subresourceRange.setAspectMask(aspectFlags)
        .setBaseMipLevel(info.baseMipLevel)
        .setLevelCount(info.mipLevels)
        .setBaseArrayLayer(info.baseArrayLayer)
        .setLayerCount(info.arrayLayers);

    vk::Image image = m_texturePool.Get(info.sourceTexture)->image;

    vk::ImageViewCreateInfo viewCreateInfo{};
    viewCreateInfo.setImage(image).setViewType(type).setFormat(format).setSubresourceRange(subresourceRange);

    vk::raii::ImageView view(m_device, viewCreateInfo);

    return m_textureViewPool.Create({.view = std::move(view)});
}

void VulkanDevice::DestroyTextureView(Resource::TextureViewHandle handle)
{
    m_textureViewPool.Destroy(handle);
}

void VulkanDevice::TextureLayoutTransition(const Desc::TextureLayoutTransitionInfo &info)
{
    vk::ImageLayout oldLayout = ToVk(info.oldLayout);
    vk::ImageLayout newLayout = ToVk(info.newLayout);
    vk::AccessFlags srcAccess = ToVk(info.srcAccessFlags);
    vk::AccessFlags dstAccess = ToVk(info.dstAccessFlags);
    vk::PipelineStageFlags srcStage = ToVk(info.srcStage);
    vk::PipelineStageFlags dstStage = ToVk(info.dstStage);
    vk::ImageAspectFlags imageAspect = ToVk(info.ascpectFlags);

    vk::Image image = m_texturePool.Get(info.texture)->image;
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;

    vk::ImageMemoryBarrier barrier{};
    barrier.setImage(image)
        .setSubresourceRange({imageAspect, info.baseMipLevel, info.mipLevels, info.baseArrayLayer, info.arrayLayers})
        .setOldLayout(oldLayout)
        .setNewLayout(newLayout)
        .setSrcAccessMask(srcAccess)
        .setDstAccessMask(dstAccess);

    commandBuffer.pipelineBarrier(srcStage, dstStage, {}, {}, {}, barrier);
}

void VulkanDevice::TextureCopyToBuffer(const Desc::TextureCopyToBufferInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;
    vk::Image image = m_texturePool.Get(info.texture)->image;
    vk::Buffer buffer = m_bufferPool.Get(info.buffer)->buffer;

    vk::ImageAspectFlags aspectFlags = ToVk(info.aspectFlags);
    vk::ImageLayout srcImageLayout = ToVk(info.textureLayout);

    vk::BufferImageCopy copy{};
    copy.setBufferOffset(info.bufferOffset)
        .setBufferRowLength(info.rowLength)
        .setBufferImageHeight(info.imageHeight)
        .setImageSubresource({aspectFlags, info.mipLevel, info.baseArrayLayer, info.arrayLayers})
        .setImageOffset({info.offset3D[0], info.offset3D[1], info.offset3D[2]})
        .setImageExtent({info.extent3D[0], info.extent3D[1], info.extent3D[2]});

    commandBuffer.copyImageToBuffer(image, srcImageLayout, buffer, {copy});
}

} // namespace Renderlib::Object
