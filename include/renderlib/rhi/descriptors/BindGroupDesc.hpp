#pragma once

#include <cstdint>

#include <vector>

#include <renderlib/rhi/resources/ResourceDefs.hpp>
#include <renderlib/rhi/types/BindTypes.hpp>

namespace Renderlib::Desc
{

struct BufferBindWriteInfo
{
    Resource::BufferHandle handle;
};

struct BindWriteInfo
{
    uint32_t binding;
    uint32_t countIndex = 0;
    Type::BindType type;

    union {
        BufferBindWriteInfo buffer;
    };
};

struct BindGroupWriteInfo
{
    Resource::BindGroupHandle bindGroup;
    std::vector<BindWriteInfo> bindings;
};

struct BindGroupCreateInfo
{
    Resource::BindGroupLayoutHandle layout;
    Resource::BindGroupPoolHandle pool;
};

struct BindBindGroupGraphicsInfo
{
    Resource::CommandBufferHandle commandBuffer;
    Resource::BindGroupHandle bindGroup;
    Resource::PipelineLayoutHandle pipelineLayout;
    uint32_t index;
};

} // namespace Renderlib::Desc
