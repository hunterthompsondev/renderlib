#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

void VulkanDevice::Draw(const Desc::DrawInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;

    commandBuffer.draw(info.vertexCount, info.instanceCount, info.firstVertex, info.firstInstance);
}

void VulkanDevice::DrawIndexed(const Desc::DrawIndexedInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;

    commandBuffer.drawIndexed(info.indexCount, info.instanceCount, info.firstIndex, info.vertexOffset,
                              info.firstInstance);
}

} // namespace Renderlib::Object
