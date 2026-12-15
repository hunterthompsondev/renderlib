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

enum class PipelineStageFlags : uint8_t
{
    None = 0,
    TopOfPipe = 1 << 0,
    ColorAttachmentOutput = 1 << 1,
    BottomOfPipe = 1 << 2,
    EarlyFragmentTests = 1 << 3,
    LateFragmentTests = 1 << 4,
    FragmentShader = 1 << 5,
    VertexShader = 1 << 6,
    Transfer = 1 << 7,
};
RENDERLIB_ENABLE_BITMASK(PipelineStageFlags);

} // namespace Renderlib::Type
