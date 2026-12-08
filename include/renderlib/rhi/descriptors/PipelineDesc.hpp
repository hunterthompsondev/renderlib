#pragma once

#include "renderlib/rhi/types/MemoryTypes.hpp"
#include <cstdint>

#include <string_view>
#include <vector>

#include <renderlib/rhi/resources/ResourceDefs.hpp>
#include <renderlib/rhi/types/MiscTypes.hpp>
#include <renderlib/rhi/types/PipelineTypes.hpp>

namespace Renderlib::Desc
{

struct PipelineShaderStageDesc
{
    Resource::ShaderModuleHandle module;
    Type::ShaderStageFlags stage;
    std::string_view entrypoint = "main";
};

struct PipelineVertexAttributeDesc
{
    uint32_t location;
    uint32_t offset;
    Type::Format format;
};

struct PipelineVertexLayoutDesc
{
    Type::PrimitiveTopology topology;
    uint32_t stride;
    std::vector<PipelineVertexAttributeDesc> attributes;
};

struct PipelineRasterizerDesc
{
    bool depthClamp = false;
    bool depthBias = false;
    bool discard = false;
    float lineWidth = 1.0f;
    Type::PolygonMode polygonMode = Type::PolygonMode::Fill;
    Type::CullModeFlags cullModeFlags = Type::CullModeFlags::None;
    Type::FrontFace frontFace = Type::FrontFace::CounterClockwise;
};

struct PipelineDepthDesc
{
    bool test = true;
    bool write = true;
    bool boundsTest = false;
    bool stencilTest = false;
    Type::CompareOp compareOp = Type::CompareOp::Less;
};

struct PipelinePushConstantRange
{
    uint32_t offset;
    uint32_t size;
    Type::ShaderStageFlags shaderStageFlags;
};

struct PipelineLayoutDesc
{
    std::vector<Resource::BindGroupLayoutHandle> bindGroups;
    std::vector<PipelinePushConstantRange> pushConstantRanges;
};

struct GraphicsPipelineDesc
{
    std::vector<PipelineShaderStageDesc> shaderStages;
    Resource::PipelineLayoutHandle layout;

    PipelineVertexLayoutDesc vertexLayout = {
        .topology = Type::PrimitiveTopology::TriangleList,
        .stride = sizeof(float) * 8,
        .attributes =
            {
                {.location = 0, .offset = 0, .format = Type::Format::RGB32Float},
                {.location = 1, .offset = sizeof(float) * 3, .format = Type::Format::RG32Float},
                {.location = 2, .offset = sizeof(float) * 5, .format = Type::Format::RGB32Float},

            },

    };
    PipelineRasterizerDesc rasterizer;
    PipelineDepthDesc depth;

    Type::BlendMode blendMode = Type::BlendMode::Opaque;
    std::vector<Type::Format> colorFormats = {Type::Format::RGBA8Unorm};
    Type::Format depthFormat = {Type::Format::D32Float};
};

} // namespace Renderlib::Desc
