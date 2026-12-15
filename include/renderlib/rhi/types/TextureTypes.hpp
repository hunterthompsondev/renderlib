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

enum class TextureLayout : uint8_t
{
    Undefined,
    ColorAttachmentOptimal,
    DepthAttachmentOptimal,
    TransferSrcOptimal,
    TransferDstOptimal,
    PresentSrcKHR,
};

enum class TextureAccessFlags : uint8_t
{
    None = 0,
    ColorAttachmentWrite = 1 << 0,
    DepthStencilAttachmentWrite = 1 << 1,
    ColorAttachmentRead = 1 << 2,
    DepthStencilAttachmentRead = 1 << 3,
    TransferRead = 1 << 4,
    TransferWrite = 1 << 5,
    ShaderRead = 1 << 6,
    ShaderWrite = 1 << 7,
};
RENDERLIB_ENABLE_BITMASK(TextureAccessFlags);

} // namespace Renderlib::Type
