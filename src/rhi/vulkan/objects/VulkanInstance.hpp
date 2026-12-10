#pragma once

#include <vulkan/vulkan_raii.hpp>

#include <renderlib/rhi/descriptors/AdapterDesc.hpp>
#include <renderlib/rhi/objects/Instance.hpp>
#include <renderlib/rhi/resources/ResourcePool.hpp>
#include <rhi/vulkan/resources/VulkanAdapter.hpp>

// Maybe move to contstructor argument in the future.
static std::vector<const char *> debugLayers = {"VK_LAYER_KHRONOS_validation"};
static std::vector<const char *> layers = {};

static std::vector<const char *> debugExtentions = {vk::EXTDebugUtilsExtensionName};
static std::vector<const char *> extensions = {};

namespace Renderlib::Object
{
class VulkanDevice;

class VulkanInstance : public Instance
{
    friend VulkanDevice;

  public:
    static std::unique_ptr<VulkanInstance> Create(const Desc::InstanceCreateInfo &info);
    ~VulkanInstance() = default;

    VulkanInstance(const VulkanInstance &) = delete;
    VulkanInstance &operator=(const VulkanInstance &) = delete;
    VulkanInstance(VulkanInstance &) = delete;
    VulkanInstance &operator=(VulkanInstance &) = delete;

    std::vector<Desc::AdapterQueryInfo> QueryAdapters() override;
    std::vector<Desc::QueueFamilyQueryInfo> QueryQueueFamilies(Resource::AdapterHandle handle) override;

    std::unique_ptr<Device> CreateDevice(const Desc::DeviceCreateInfo &info) override;

  private:
    VulkanInstance(const Desc::InstanceCreateInfo &info);

    vk::raii::Context m_context;
    vk::raii::Instance m_instance = nullptr;
    vk::raii::DebugUtilsMessengerEXT m_debugMessenger = nullptr;

    Resource::ResourcePool<Resource::VulkanAdapter, Resource::AdapterTag> m_adapterPool;
};

} // namespace Renderlib::Object
