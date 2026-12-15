#pragma once

#include <cstdint>

#include <renderlib/rhi/resources/ResourceDefs.hpp>

namespace Renderlib::Desc
{

struct DrawInfo
{
    Resource::CommandBufferHandle commandBuffer;
    uint32_t vertexCount;
    uint32_t instanceCount;
    uint32_t firstVertex;
    uint32_t firstInstance;
};

struct DrawIndexedInfo
{
    Resource::CommandBufferHandle commandBuffer;
    uint32_t indexCount;
    uint32_t instanceCount;
    uint32_t firstIndex;
    uint32_t vertexOffset;
    uint32_t firstInstance;
};

} // namespace Renderlib::Desc
