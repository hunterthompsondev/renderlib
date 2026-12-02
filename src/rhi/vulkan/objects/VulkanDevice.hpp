#pragma once

#include <deque>
#include <vulkan/vulkan_raii.hpp>

#include <renderlib/rhi/objects/Device.hpp>
#include <renderlib/rhi/resources/Resources.hpp>
#include <rhi/vulkan/resources/Resources.hpp>

#include "VulkanQueueFamily.hpp"
#include "renderlib/rhi/resources/ResourcePool.hpp"

// Maybe move to contstructor argument in the future.
static std::vector<const char *> debugDeviceExtentions = {};
static std::vector<const char *> deviceExtensions = {};

namespace Renderlib::Object
{
class VulkanDevice : public Device
{
  public:
    VulkanDevice(const Desc::DeviceDesc &desc, const vk::raii::PhysicalDevice &physicalDevice);
    ~VulkanDevice() = default;

    VulkanDevice(const VulkanDevice &) = delete;
    VulkanDevice &operator=(const VulkanDevice &) = delete;
    VulkanDevice(VulkanDevice &) = delete;
    VulkanDevice &operator=(VulkanDevice &) = delete;

    std::vector<QueueFamily *> GetQueueFamilies() override;

    // Resource creation
    Resource::ShaderModuleHandle CreateShaderModule(const Desc::ShaderModuleDesc &desc) override;
    void DestoryShaderModule(Resource::ShaderModuleHandle handle) override;

  private:
    vk::raii::Device m_device = nullptr;
    std::deque<VulkanQueueFamily> m_queueFamilies;

    // Resource pools
    Resource::ResourcePool<Resource::VulkanShaderModule, Resource::ShaderModuleTag> m_shaderModulePool;
};

} // namespace Renderlib::Object
