#include "VulkanDevice.hpp"

namespace Renderlib::Object
{
void VulkanDevice::BeginRecording(const Desc::BeginRecordingInfo &info)
{
    vk::CommandBuffer cmd = m_commandBufferPool.Get(info.commandBuffer)->buffer;

    vk::CommandBufferBeginInfo beginInfo{};
    beginInfo.setFlags(vk::CommandBufferUsageFlagBits::eOneTimeSubmit);

    cmd.begin(beginInfo);
}

void VulkanDevice::EndRecording(const Desc::EndRecordingInfo &info)
{
    vk::CommandBuffer cmd = m_commandBufferPool.Get(info.commandBuffer)->buffer;
    cmd.end();
};

} // namespace Renderlib::Object
