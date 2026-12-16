#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

void VulkanDevice::SetViewport(const Desc::SetViewportInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;

    vk::Viewport viewport{};
    viewport.setX(info.offset[0])
        .setY(info.offset[1])
        .setWidth(info.extent[0])
        .setHeight(info.extent[1])
        .setMinDepth(info.minDepth)
        .setMaxDepth(info.maxDepth);

    commandBuffer.setViewport(0, viewport);
}

void VulkanDevice::SetScissor(const Desc::SetScissorInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;

    commandBuffer.setScissor(0, vk::Rect2D{{info.offset[0], info.offset[1]}, {info.extent[0], info.extent[1]}});
}

} // namespace Renderlib::Object
