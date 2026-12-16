#include "VulkanDevice.hpp"
#include "vulkan/vulkan.hpp"

namespace Renderlib::Object
{

Resource::BindGroupHandle VulkanDevice::CreateBindGroup(const Desc::BindGroupCreateInfo &info)
{
    vk::DescriptorSetLayout layout = m_descriptorSetLayoutPool.Get(info.layout)->layout;
    vk::DescriptorPool pool = m_descriptorPoolPool.Get(info.pool)->pool;

    vk::DescriptorSetAllocateInfo descriptorSetAllocateInfo{};
    descriptorSetAllocateInfo.setDescriptorPool(pool).setSetLayouts(layout);

    vk::raii::DescriptorSets sets(m_device, descriptorSetAllocateInfo);

    return m_descriptorSetPool.Create({.set = std::move(sets[0]), .layout = layout, .pool = pool});
}

void VulkanDevice::DestroyBindGroup(Resource::BindGroupHandle handle)
{
    m_descriptorSetPool.Destroy(handle);
}

void VulkanDevice::WriteBindGroup(const Desc::BindGroupWriteInfo &info)
{
    Resource::VulkanDescriptorSet *vkSet = m_descriptorSetPool.Get(info.bindGroup);
    vk::DescriptorSet set = m_descriptorSetPool.Get(info.bindGroup)->set;
    vk::DescriptorSetLayout layout = vkSet->layout;

    std::vector<vk::WriteDescriptorSet> writes;

    std::vector<vk::DescriptorBufferInfo> bufferInfos;
    bufferInfos.reserve(info.bindings.size());

    for (const auto &binding : info.bindings)
    {
        vk::DescriptorType type = ToVk(binding.type);

        vk::WriteDescriptorSet write{};
        write.setDstSet(set)
            .setDstBinding(binding.binding)
            .setDstArrayElement(binding.countIndex)
            .setDescriptorType(type);

        if (type == vk::DescriptorType::eUniformBuffer || type == vk::DescriptorType::eStorageBuffer)
        {
            Resource::VulkanBuffer *buffer = m_bufferPool.Get(binding.buffer.handle);

            vk::DescriptorBufferInfo bufferInfo{};
            bufferInfo.setBuffer(buffer->buffer).setRange(VK_WHOLE_SIZE);

            bufferInfos.push_back(bufferInfo);

            write.setBufferInfo(bufferInfos.back());
        }

        writes.push_back(write);
    }

    m_device.updateDescriptorSets(writes, {});
}

void VulkanDevice::BindBindGroupGraphics(const Desc::BindBindGroupGraphicsInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;
    vk::DescriptorSet set = m_descriptorSetPool.Get(info.bindGroup)->set;
    vk::PipelineLayout pipelineLayout = m_pipelineLayoutPool.Get(info.pipelineLayout)->layout;

    commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, pipelineLayout, info.index, set, {});
}

} // namespace Renderlib::Object
