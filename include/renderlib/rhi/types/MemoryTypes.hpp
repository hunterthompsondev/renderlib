#pragma once

#include <cstdint>

#include <renderlib/utils/Bitmask.hpp>

namespace Renderlib::Type
{

enum class MemoryPropertyFlags : uint8_t
{
    DeviceLocal = 0,
    HostVisible = 1 << 0,
    HostCoherent = 1 << 1,
    HostCached = 1 << 2,
};
RENDERLIB_ENABLE_BITMASK(MemoryPropertyFlags);

} // namespace Renderlib::Type
