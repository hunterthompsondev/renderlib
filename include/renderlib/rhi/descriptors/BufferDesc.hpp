#pragma once

#include <cstdint>

#include <renderlib/rhi/types/BufferTypes.hpp>
#include <renderlib/rhi/types/MemoryTypes.hpp>

namespace Renderlib::Desc
{

struct BufferDesc
{
    Type::MemoryPropertyFlags memoryPropertyFlags;
    Type::BufferUsageFlags bufferUsageFlags;
    uint64_t size;
};

} // namespace Renderlib::Desc
