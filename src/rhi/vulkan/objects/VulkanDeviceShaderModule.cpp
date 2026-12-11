#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

Resource::ShaderModuleHandle VulkanDevice::CreateShaderModule(const Desc::ShaderModuleCreateInfo &info)
{
    std::span<const uint32_t> words(reinterpret_cast<const uint32_t *>(info.code.data()),
                                    info.code.size() / sizeof(uint32_t));

    vk::ShaderModuleCreateInfo moduleCreateInfo{};
    moduleCreateInfo.setCode(words);

    vk::raii::ShaderModule module(m_device, moduleCreateInfo);

    return m_shaderModulePool.Create({.module = std::move(module)});
}

void VulkanDevice::DestoryShaderModule(Resource::ShaderModuleHandle handle)
{
    m_shaderModulePool.Destroy(handle);
}

} // namespace Renderlib::Object
