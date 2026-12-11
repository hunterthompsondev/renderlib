#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

Resource::BindGroupLayoutHandle VulkanDevice::CreateBindGroupLayout(const Desc::BindGroupLayoutCreateInfo &info)
{
    std::vector<vk::DescriptorSetLayoutBinding> bindings;
    bindings.reserve(info.bindings.size());
    for (const auto &binding : info.bindings)
    {
        vk::DescriptorSetLayoutBinding vkBinding{};
        vkBinding.setBinding(binding.binding)
            .setDescriptorCount(binding.count)
            .setDescriptorType(ToVk(binding.type))
            .setStageFlags(ToVk(binding.shaderStageFlags));
        bindings.push_back(vkBinding);
    }

    vk::DescriptorSetLayoutCreateInfo descriptorLayoutCreateInfo{};
    descriptorLayoutCreateInfo.setBindings(bindings);

    vk::raii::DescriptorSetLayout layout(m_device, descriptorLayoutCreateInfo);

    return m_descriptorSetLayoutPool.Create({.layout = std::move(layout), .bindings = bindings});
}

void VulkanDevice::DestoryBindGroupLayout(Resource::BindGroupLayoutHandle handle)
{
    m_descriptorSetLayoutPool.Destroy(handle);
};

} // namespace Renderlib::Object
