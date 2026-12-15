#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

void VulkanDevice::SetViewport(const Desc::SetViewportInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;

    commandBuffer.setViewport(
        0, vk::Viewport{info.offset[0], info.offset[1], info.extent[0], info.offset[1], info.minDepth, info.maxDepth});
}

void VulkanDevice::SetScissor(const Desc::SetScissorInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;

    commandBuffer.setScissor(0, vk::Rect2D{{info.offset[0], info.offset[1]}, {info.extent[0], info.extent[1]}});
}

} // namespace Renderlib::Object
