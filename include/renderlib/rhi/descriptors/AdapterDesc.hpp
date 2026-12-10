#pragma once

#include <cstdint>

#include <string>

#include <renderlib/rhi/resources/ResourceDefs.hpp>
#include <renderlib/rhi/types/AdapterTypes.hpp>

namespace Renderlib::Desc
{

struct AdapterQueryInfo
{
    Resource::AdapterHandle handle;
    std::string name;
    Type::AdapterType type = Type::AdapterType::Other;
    uint32_t vendorId = 0; // raw PCI id
    uint32_t deviceId = 0;
    uint64_t dedicatedVideoMemory = 0; // bytes
};

} // namespace Renderlib::Desc
