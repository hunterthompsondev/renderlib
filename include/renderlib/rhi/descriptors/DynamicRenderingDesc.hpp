#pragma once

#include <cstdint>

#include <renderlib/rhi/resources/ResourceDefs.hpp>

namespace Renderlib::Desc
{

struct SetViewportInfo
{
    Resource::CommandBufferHandle commandBuffer;
    float extentX;
    float extentY;
    float offsetX = 0.0f;
    float offsetY = 0.0f;
    float minDepth = 0.0f;
    float maxDepth = 1.0f;
};

struct SetScissorInfo
{
    Resource::CommandBufferHandle commandBuffer;
    uint32_t extentX;
    uint32_t extentY;
    int32_t offsetX = 0;
    int32_t offsetY = 0;
};

} // namespace Renderlib::Desc
