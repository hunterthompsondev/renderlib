#pragma once

#include <cstdint>

#include <renderlib/utils/Bitmask.hpp>

namespace Renderlib::Type
{

enum class ShaderStageFlags : uint8_t
{
    None = 0,
    Vertex = 1 << 0,
    Fragment = 1 << 1,
    Compute = 1 << 2,
};
RENDERLIB_ENABLE_BITMASK(ShaderStageFlags);

} // namespace Renderlib::Type
