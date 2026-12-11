#pragma once

#include <cstdint>

#include <renderlib/utils/Bitmask.hpp>

namespace Renderlib::Type
{

enum class TextureType : uint8_t
{
    Texture1D,
    Texture2D,
    Texture3D,
};

enum class TextureViewType : uint8_t
{
    Texture1D,
    Texture2D,
    Texture3D,
    TextureCube,
    Texture1DArray,
    Texture2DArray,
    TextureCubeArray,
};

enum class TextureUsageFlags : uint8_t
{
    Sampled = 1 << 0,
    ColorAttachment = 1 << 1,
    DepthStencil = 1 << 2,
    Storage = 1 << 3,
    TransferSrc = 1 << 4,
    TransferDst = 1 << 5,
};
RENDERLIB_ENABLE_BITMASK(TextureUsageFlags);

enum class TextureAspectFlags : uint8_t
{
    None = 0,
    Color = 1 << 0,
    Depth = 1 << 1,
    Stencil = 1 << 2,
};
RENDERLIB_ENABLE_BITMASK(TextureAspectFlags);

} // namespace Renderlib::Type
