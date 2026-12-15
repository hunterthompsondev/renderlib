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
    float offsetX;
    float offsetY;
    float minDepth;
    float maxDepth;
};

struct SetScissorInfo
{
    Resource::CommandBufferHandle commandBuffer;
    uint32_t extentX;
    uint32_t extentY;
    int32_t offsetX;
    int32_t offsetY;
};

} // namespace Renderlib::Desc
