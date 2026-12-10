#pragma once

#include <memory>
#include <vector>

#include <renderlib/rhi/descriptors/AdapterDesc.hpp>
#include <renderlib/rhi/descriptors/DeviceDesc.hpp>
#include <renderlib/rhi/descriptors/InstanceDesc.hpp>
#include <renderlib/rhi/descriptors/QueueFamilyDesc.hpp>
#include <renderlib/rhi/resources/ResourceDefs.hpp>

#include "Device.hpp"

namespace Renderlib::Object
{

class Instance
{
  public:
    static std::unique_ptr<Instance> Create(const Desc::InstanceCreateInfo &info);
    virtual ~Instance() = default;

    Instance(const Instance &) = delete;
    Instance &operator=(const Instance &) = delete;
    Instance(Instance &) = delete;
    Instance &operator=(Instance &) = delete;

    virtual std::vector<Desc::AdapterQueryInfo> QueryAdapters() = 0;
    virtual std::vector<Desc::QueueFamilyQueryInfo> QueryQueueFamilies(Resource::AdapterHandle handle) = 0;

    virtual std::unique_ptr<Device> CreateDevice(const Desc::DeviceCreateInfo &info) = 0;

  protected:
    Instance(const Desc::InstanceCreateInfo &info);
};

} // namespace Renderlib::Object
