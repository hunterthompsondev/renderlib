#pragma once

#include <cstdint>

#include <renderlib/rhi/resources/ResourceDefs.hpp>

#include <vector>

namespace Renderlib::Desc
{

struct DeviceQueueCreateInfo
{
    uint32_t familyIndex;
    std::vector<float> priorites; // Length encodes queue amount
};

struct DeviceCreateInfo
{
    Resource::AdapterHandle adapter;
    std::vector<DeviceQueueCreateInfo> queues;
    bool debugMode = false;
};

} // namespace Renderlib::Desc
