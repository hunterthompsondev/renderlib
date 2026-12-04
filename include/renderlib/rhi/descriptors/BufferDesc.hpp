#pragma once

#include <cstdint>

#include <renderlib/rhi/types/Types.hpp>

namespace Renderlib::Desc
{

struct BufferDesc
{
    Type::MemoryPropertyFlags memoryPropertyFlags;
    Type::BufferUsageFlags bufferUsageFlags;
    uint64_t size;
};

} // namespace Renderlib::Desc
