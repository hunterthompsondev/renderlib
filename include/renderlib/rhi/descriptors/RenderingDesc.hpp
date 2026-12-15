#pragma once

#include <cstdint>

#include <array>
#include <vector>

#include <renderlib/rhi/resources/ResourceDefs.hpp>
#include <renderlib/rhi/types/MiscTypes.hpp>

namespace Renderlib::Desc
{

struct BeginRenderingColorAttachmentInfo
{
    Resource::TextureViewHandle view;
    Type::AttachmentLoadOp loadOp;
    Type::AttachmentStoreOp storeOp;
    std::array<float, 4> clear;
};

struct BeginRenderingDepthAttachmentInfo
{
    Resource::TextureViewHandle view;
    Type::AttachmentLoadOp loadOp;
    Type::AttachmentStoreOp storeOp;
    float clear;
};

struct BeginRenderingInfo
{
    Resource::CommandBufferHandle commandBuffer;
    std::array<uint32_t, 2> extent;
    std::array<int32_t, 2> offset;
    std::vector<BeginRenderingColorAttachmentInfo> colorAttachments;
    BeginRenderingDepthAttachmentInfo depthAttachment;
};

struct EndRenderingInfo
{
    Resource::CommandBufferHandle commandBuffer;
};

} // namespace Renderlib::Desc
