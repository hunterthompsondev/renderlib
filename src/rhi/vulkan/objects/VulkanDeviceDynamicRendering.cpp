#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

void VulkanDevice::SetViewport(const Desc::SetViewportInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;

    commandBuffer.setViewport(
        0, vk::Viewport{info.offsetX, info.offsetY, info.extentX, info.offsetY, info.minDepth, info.maxDepth});
}

void VulkanDevice::SetScissor(const Desc::SetScissorInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;

    commandBuffer.setScissor(0, vk::Rect2D{{info.offsetX, info.offsetY}, {info.extentX, info.extentY}});
}

} // namespace Renderlib::Object
