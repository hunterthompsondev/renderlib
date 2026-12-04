#pragma once

#include <vector>

#include <renderlib/rhi/descriptors/Descriptors.hpp>
#include <renderlib/rhi/resources/Resources.hpp>

#include "QueueFamily.hpp"

namespace Renderlib::Object
{
class Device
{
  public:
    Device(const Desc::DeviceDesc &desc);
    virtual ~Device() = default;

    Device(const Device &) = delete;
    Device &operator=(const Device &) = delete;
    Device(Device &) = delete;
    Device &operator=(Device &) = delete;

    virtual std::vector<QueueFamily *> GetQueueFamilies() = 0;

    // Resource Creation
    virtual Resource::ShaderModuleHandle CreateShaderModule(const Desc::ShaderModuleDesc &desc) = 0;
    virtual void DestoryShaderModule(Resource::ShaderModuleHandle handle) = 0;

    virtual Resource::BufferHandle CreateBuffer(const Desc::BufferDesc &desc) = 0;
    virtual void DestroyBuffer(Resource::BufferHandle handle) = 0;

  protected:
    Desc::DeviceDesc m_desc;
};

} // namespace Renderlib::Object
