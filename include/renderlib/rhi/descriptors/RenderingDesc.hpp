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
    Type::AttachmentLoadOp loadOp = Type::AttachmentLoadOp::Clear;
    Type::AttachmentStoreOp storeOp = Type::AttachmentStoreOp::Store;
    std::array<float, 4> clear = {0.0f, 0.0f, 0.0f, 1.0f};
};

struct BeginRenderingDepthAttachmentInfo
{
    Resource::TextureViewHandle view;
    Type::AttachmentLoadOp loadOp = Type::AttachmentLoadOp::Clear;
    Type::AttachmentStoreOp storeOp = Type::AttachmentStoreOp::DontCare;
    float clear = 1.0f;
};

struct BeginRenderingInfo
{
    Resource::CommandBufferHandle commandBuffer;

    uint32_t width;
    uint32_t height;
    uint32_t xOffset = 0;
    uint32_t yOffset = 0;
    std::vector<BeginRenderingColorAttachmentInfo> colorAttachments;
    BeginRenderingDepthAttachmentInfo depthAttachment;
};

struct EndRenderingInfo
{
    Resource::CommandBufferHandle commandBuffer;
};

} // namespace Renderlib::Desc
