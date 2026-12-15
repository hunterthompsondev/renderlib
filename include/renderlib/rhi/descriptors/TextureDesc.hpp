#pragma once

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
    Type::TextureType type = Type::TextureType::Texture2D;
    Type::TextureUsageFlags usageFlags = Type::TextureUsageFlags::Sampled | Type::TextureUsageFlags::TransferDst;
    Type::Format format = Type::Format::BGRA8Unorm;
    Type::MemoryPropertyFlags memoryPropertyFlags = Type::MemoryPropertyFlags::DeviceLocal;

    uint32_t width;
    uint32_t height;
    uint32_t depth = 1;

    uint32_t mipLevels = 1;
    uint32_t arrayLayers = 1;

    bool cubeCompatible = false;
};

struct TextureViewCreateInfo
{
    Resource::TextureHandle sourceTexture;
    Type::TextureViewType type = Type::TextureViewType::Texture2D;
    Type::TextureAspectFlags aspectFlags = Type::TextureAspectFlags::Color;
    Type::Format format = Type::Format::BGRA8Unorm;

    uint32_t baseMipLevel = 0;
    uint32_t mipLevels = 1;
    uint32_t baseArrayLayer = 0;
    uint32_t arrayLayers = 1;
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
    uint32_t baseMipLevel = 0;
    uint32_t mipLevels = 1;
    uint32_t baseArrayLayer = 0;
    uint32_t arrayLayers = 1;
};

struct TextureCopyToBufferInfo
{
    Resource::CommandBufferHandle commandBuffer;
    Resource::TextureHandle texture;
    Resource::BufferHandle buffer;

    Type::TextureLayout textureLayout;

    Type::TextureAspectFlags aspectFlags;

    std::vector<uint32_t> extent;
    std::vector<int32_t> offset = {0, 0, 0};

    uint32_t bufferOffset = 0;
    uint32_t rowLength = 0;
    uint32_t imageHeight = 0;

    uint32_t mipLevel = 0;
    uint32_t baseArrayLayer = 0;
    uint32_t arrayLayers = 1;
};

} // namespace Renderlib::Desc
