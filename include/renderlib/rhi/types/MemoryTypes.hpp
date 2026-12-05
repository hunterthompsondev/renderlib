#pragma once

#include <cstdint>

#include <renderlib/utils/Bitmask.hpp>

namespace Renderlib::Type
{

enum class MemoryPropertyFlags : uint8_t
{
    None = 0,
    DeviceLocal = 1 << 0,
    HostVisible = 1 << 1,
    HostCoherent = 1 << 2,
    HostCached = 1 << 3,
};
RENDERLIB_ENABLE_BITMASK(MemoryPropertyFlags);

} // namespace Renderlib::Type
