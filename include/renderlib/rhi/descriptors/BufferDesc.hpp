#pragma once

#include <cstdint>

#include <renderlib/rhi/resources/ResourceDefs.hpp>
#include <renderlib/rhi/types/BufferTypes.hpp>
#include <renderlib/rhi/types/MemoryTypes.hpp>
#include <renderlib/rhi/types/MiscTypes.hpp>

namespace Renderlib::Desc
{

struct BufferCreateInfo
{
    Type::MemoryPropertyFlags memoryPropertyFlags;
    Type::BufferUsageFlags bufferUsageFlags;
    uint64_t size;
};

struct BindVertexBufferInfo
{
    Resource::CommandBufferHandle commandBuffer;
    Resource::BufferHandle buffer;
    uint32_t binding;
    uint64_t offset;
};

struct BindIndexBufferInfo
{
    Resource::CommandBufferHandle commandBuffer;
    Resource::BufferHandle buffer;
    Type::IndexType indexType;
    uint64_t offset;
};

} // namespace Renderlib::Desc
