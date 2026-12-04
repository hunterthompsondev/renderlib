#pragma once

#include <cstdint>

#include <renderlib/utils/Bitmask.hpp>

namespace Renderlib::Type
{

enum class BufferUsageFlags : uint8_t
{
    TransferSrc = 0,
    TransferDst = 1 << 0,
    Vertex = 1 << 1,
    Index = 1 << 2,
    Uniform = 1 << 3,
    Storage = 1 << 4,
};
RENDERLIB_ENABLE_BITMASK(BufferUsageFlags);

} // namespace Renderlib::Type
