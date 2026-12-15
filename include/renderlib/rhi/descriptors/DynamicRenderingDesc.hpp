#pragma once

#include <cstdint>

#include <array>

#include <renderlib/rhi/resources/ResourceDefs.hpp>

namespace Renderlib::Desc
{

struct SetViewportInfo
{
    Resource::CommandBufferHandle commandBuffer;
    std::array<float, 2> extent;
    std::array<float, 2> offset;
    float minDepth;
    float maxDepth;
};

struct SetScissorInfo
{
    Resource::CommandBufferHandle commandBuffer;
    std::array<uint32_t, 2> extent;
    std::array<int32_t, 2> offset;
};

} // namespace Renderlib::Desc
