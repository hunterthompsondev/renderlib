#pragma once

#include <cstdint>

#include <renderlib/rhi/types/AdapterTypes.hpp>

namespace Renderlib::Desc
{

struct QueueFamilyQueryInfo
{
    uint32_t index;
    Type::AdapterQueueFlags flags;
    uint32_t count;
};

struct QueueFamilyCreateInfo
{
    uint32_t familyIndex;
    uint32_t queueCount;
};

} // namespace Renderlib::Desc
