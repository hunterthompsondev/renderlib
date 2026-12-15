#include "VulkanDevice.hpp"

namespace Renderlib::Object
{
void VulkanDevice::BeginRendering(const Desc::BeginRenderingInfo &info)
{
    vk::CommandBuffer cmd = m_commandBufferPool.Get(info.commandBuffer)->buffer;

    std::vector<vk::RenderingAttachmentInfo> colorAttachments;
    colorAttachments.reserve(info.colorAttachments.size());
    for (const auto &attachmentInfo : info.colorAttachments)
    {
        vk::AttachmentStoreOp storeOp = ToVk(attachmentInfo.storeOp);
        vk::AttachmentLoadOp loadOp = ToVk(attachmentInfo.loadOp);

        vk::RenderingAttachmentInfo attachment{};
        vk::ImageView colorView = m_textureViewPool.Get(attachmentInfo.view)->view;
        attachment.setImageView(colorView)
            .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setLoadOp(loadOp)
            .setStoreOp(storeOp)
            .setClearValue(vk::ClearValue{
                vk::ClearColorValue{attachmentInfo.clear},
            });

        colorAttachments.push_back(attachment);
    }

    vk::RenderingAttachmentInfo depthAttachment;
    vk::AttachmentStoreOp storeOp = ToVk(info.depthAttachment.storeOp);
    vk::AttachmentLoadOp loadOp = ToVk(info.depthAttachment.loadOp);

    vk::RenderingAttachmentInfo attachment{};
    vk::ImageView colorView = m_textureViewPool.Get(info.depthAttachment.view)->view;
    attachment.setImageView(colorView)
        .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
        .setLoadOp(loadOp)
        .setStoreOp(storeOp)
        .setClearValue(vk::ClearValue{
            vk::ClearDepthStencilValue{info.depthAttachment.clear},
        });

    vk::RenderingInfo renderingInfo{};
    renderingInfo.setRenderArea(vk::Rect2D{{info.offset[0], info.offset[1]}, {info.extent[0], info.extent[1]}})
        .setLayerCount(1)
        .setColorAttachments(colorAttachments)
        .setPDepthAttachment(&depthAttachment);

    cmd.beginRendering(renderingInfo);
};

void VulkanDevice::EndRendering(const Desc::EndRenderingInfo &info)
{
    vk::CommandBuffer cmd = m_commandBufferPool.Get(info.commandBuffer)->buffer;
    cmd.endRendering();
}

} // namespace Renderlib::Object
