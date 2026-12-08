#pragma once

#include <cstdint>

#include <vector>

#include <renderlib/rhi/resources/ResourceDefs.hpp>
#include <renderlib/rhi/types/BindTypes.hpp>
#include <renderlib/rhi/types/PipelineTypes.hpp>

namespace Renderlib::Desc
{

struct BindLayoutDesc
{
    uint32_t binding;
    Type::BindType type;
    Type::ShaderStageFlags shaderStageFlags;
    uint32_t count = 1;
};

struct BindGroupLayoutDesc
{
    std::vector<BindLayoutDesc> bindings;
};

} // namespace Renderlib::Desc
