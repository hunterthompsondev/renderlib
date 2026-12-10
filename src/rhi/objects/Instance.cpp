#include <renderlib/rhi/objects/Instance.hpp>

#include <rhi/vulkan/objects/VulkanInstance.hpp>

namespace Renderlib::Object
{
std::unique_ptr<Instance> Instance::Create(const Desc::InstanceCreateInfo &info)
{
    switch (info.backend)
    {
    case Type::Backend::Vulkan:
        return VulkanInstance::Create(info);
    default:
        return VulkanInstance::Create(info);
    }
}

Instance::Instance(const Desc::InstanceCreateInfo &info)
{
}

}; // namespace Renderlib::Object
