#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

Resource::BindGroupPoolHandle VulkanDevice::CreateBindGroupPool()
{
    // Maybe expose layer
    std::array<vk::DescriptorPoolSize, 4> poolSizes{
        vk::DescriptorPoolSize{vk::DescriptorType::eUniformBuffer, 256},
        vk::DescriptorPoolSize{vk::DescriptorType::eStorageBuffer, 256},
        vk::DescriptorPoolSize{vk::DescriptorType::eCombinedImageSampler, 256},
        vk::DescriptorPoolSize{vk::DescriptorType::eStorageImage, 64},
    };

    vk::DescriptorPoolCreateInfo poolCreateInfo{};
    poolCreateInfo.setPoolSizes(poolSizes).setMaxSets(512).setFlags(
        vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet);

    vk::raii::DescriptorPool pool(m_device, poolCreateInfo);

    return m_descriptorPoolPool.Create({.pool = std::move(pool)});
}

void VulkanDevice::DestroyBindGroupPool(Resource::BindGroupPoolHandle handle)
{
    m_descriptorPoolPool.Destroy(handle);
}

void VulkanDevice::ResetBindGroupPool(Resource::BindGroupPoolHandle handle)
{
    Resource::VulkanDescriptorPool *pool = m_descriptorPoolPool.Get(handle);
    pool->pool.reset();
}

} // namespace Renderlib::Object
