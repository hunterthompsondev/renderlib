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

enum class PrimitiveTopology : uint8_t
{
    PointList,
    LineList,
    TriangleList
};

enum class CullModeFlags : uint8_t
{
    None = 0,
    Back = 1 << 0,
    Front = 1 << 1,
};
RENDERLIB_ENABLE_BITMASK(CullModeFlags);

enum class PolygonMode : uint8_t
{
    Fill,
    Line,
    Point,
};

enum class FrontFace : uint8_t
{
    CounterClockwise,
    Clockwise,
};

enum class BlendMode : uint8_t
{
    None,
    Opaque,
    Alpha,
    Additive,
};

} // namespace Renderlib::Type
