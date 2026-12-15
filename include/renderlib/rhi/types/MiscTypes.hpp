#pragma once

#include <cstdint>

namespace Renderlib::Type
{

enum class Format : uint8_t
{
    Undefined = 0,

    // Color
    R8Unorm,
    RG8Unorm,
    RGBA8Unorm,
    RGBA8Srgb,
    BGRA8Unorm,
    BGRA8Srgb,

    R16Float,
    RG16Float,
    RGBA16Float,

    R32Uint,
    R32Float,
    RG32Float,
    RGB32Float,
    RGBA32Float,

    RG11B10Float,

    // Depth / stencil
    D32Float,
    D32FloatS8Uint,

    // Compressed
    BC7Unorm,
    BC7Srgb
};

enum class CompareOp : uint8_t
{
    Always,
    Equal,
    Greater,
    Less,
};

enum class AttachmentLoadOp : uint8_t
{
    Load,
    Clear,
    DontCare,
};

enum class AttachmentStoreOp : uint8_t
{
    Store,
    DontCare,
};

enum class IndexType : uint8_t
{
    UInt16,
    UInt32,
};

} // namespace Renderlib::Type
