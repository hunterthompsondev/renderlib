#pragma once

#include <array>
#include <vector>

#include <renderlib/rhi/resources/ResourceDefs.hpp>
#include <renderlib/rhi/types/MemoryTypes.hpp>
#include <renderlib/rhi/types/MiscTypes.hpp>
#include <renderlib/rhi/types/PipelineTypes.hpp>
#include <renderlib/rhi/types/TextureTypes.hpp>

namespace Renderlib::Desc
{

struct TextureCreateInfo
{
    Type::TextureType type;
    Type::TextureUsageFlags usageFlags;
    Type::Format format;
    Type::MemoryPropertyFlags memoryPropertyFlags;

    std::array<uint32_t, 3> extent3D;

    uint32_t mipLevels;
    uint32_t arrayLayers;

    bool cubeCompatible;
};

struct TextureViewCreateInfo
{
    Resource::TextureHandle sourceTexture;
    Type::TextureViewType type;
    Type::TextureAspectFlags aspectFlags;
    Type::Format format;

    uint32_t baseMipLevel;
    uint32_t mipLevels;
    uint32_t baseArrayLayer;
    uint32_t arrayLayers;
};

struct TextureLayoutTransitionInfo
{
    Resource::CommandBufferHandle commandBuffer;
    Resource::TextureHandle texture;
    Type::TextureLayout oldLayout;
    Type::TextureLayout newLayout;
    Type::TextureAccessFlags srcAccessFlags;
    Type::TextureAccessFlags dstAccessFlags;
    Type::PipelineStageFlags srcStage;
    Type::PipelineStageFlags dstStage;
    Type::TextureAspectFlags ascpectFlags;
    uint32_t baseMipLevel;
    uint32_t mipLevels;
    uint32_t baseArrayLayer;
    uint32_t arrayLayers;
};

struct TextureCopyToBufferInfo
{
    Resource::CommandBufferHandle commandBuffer;
    Resource::TextureHandle texture;
    Resource::BufferHandle buffer;

    Type::TextureLayout textureLayout;

    Type::TextureAspectFlags aspectFlags;

    std::array<uint32_t, 3> extent3D;
    std::array<int32_t, 3> offset3D;

    uint32_t bufferOffset;
    uint32_t rowLength;
    uint32_t imageHeight;

    uint32_t mipLevel;
    uint32_t baseArrayLayer;
    uint32_t arrayLayers;
};

} // namespace Renderlib::Desc
