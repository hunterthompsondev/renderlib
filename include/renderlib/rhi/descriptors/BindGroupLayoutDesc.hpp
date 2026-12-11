#pragma once

#include <cstdint>

#include <vector>

#include <renderlib/rhi/resources/ResourceDefs.hpp>
#include <renderlib/rhi/types/BindTypes.hpp>
#include <renderlib/rhi/types/PipelineTypes.hpp>

namespace Renderlib::Desc
{

struct BindLayoutCreateInfo
{
    uint32_t binding;
    Type::BindType type;
    Type::ShaderStageFlags shaderStageFlags;
    uint32_t count = 1;
};

struct BindGroupLayoutCreateInfo
{
    std::vector<BindLayoutCreateInfo> bindings;
};

} // namespace Renderlib::Desc
