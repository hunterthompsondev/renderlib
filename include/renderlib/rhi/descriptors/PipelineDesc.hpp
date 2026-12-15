#pragma once

#include <cstdint>

#include <string_view>
#include <vector>

#include <renderlib/rhi/resources/ResourceDefs.hpp>
#include <renderlib/rhi/types/MiscTypes.hpp>
#include <renderlib/rhi/types/PipelineTypes.hpp>

namespace Renderlib::Desc
{

struct PipelineShaderStageCreateInfo
{
    Resource::ShaderModuleHandle module;
    Type::ShaderStageFlags stage;
    std::string_view entrypoint = "main";
};

struct PipelineVertexAttribute
{
    uint32_t location;
    uint32_t offset;
    Type::Format format;
};

struct PipelineInputAssemblerCreateInfo
{
    Type::PrimitiveTopology topology;
    uint32_t stride;
    std::vector<PipelineVertexAttribute> attributes;
};

struct PipelineRasterizerCreateInfo
{
    bool depthClamp = false;
    bool depthBias = false;
    bool discard = false;
    float lineWidth = 1.0f;
    Type::PolygonMode polygonMode = Type::PolygonMode::Fill;
    Type::CullModeFlags cullModeFlags = Type::CullModeFlags::None;
    Type::FrontFace frontFace = Type::FrontFace::CounterClockwise;
};

struct PipelineDepthAttachmentCreateInfo
{
    bool test = true;
    bool write = true;
    bool boundsTest = false;
    bool stencilTest = false;
    Type::CompareOp compareOp = Type::CompareOp::Less;
    Type::Format format = Type::Format::D32Float;
};

struct PipelineColorAttachmentsCreateInfo
{
    Type::BlendMode blendMode = Type::BlendMode::Opaque;
    std::vector<Type::Format> formats = {Type::Format::RGBA8Unorm};
};

struct PipelinePushConstantRange
{
    uint32_t offset;
    uint32_t size;
    Type::ShaderStageFlags shaderStageFlags;
};

struct PipelineLayoutCreateInfo
{
    std::vector<Resource::BindGroupLayoutHandle> bindGroups;
    std::vector<PipelinePushConstantRange> pushConstantRanges;
};

struct GraphicsPipelineCreateInfo
{
    Resource::PipelineLayoutHandle layout;
    std::vector<PipelineShaderStageCreateInfo> shaderStages;

    PipelineInputAssemblerCreateInfo inputAssembler;
    PipelineRasterizerCreateInfo rasterizer;
    PipelineDepthAttachmentCreateInfo depthAttachment;
    PipelineColorAttachmentsCreateInfo colorAttachments;
};

struct BindGraphicsPipelineInfo
{
    Resource::CommandBufferHandle commandBuffer;
    Resource::GraphicsPipelineHandle pipeline;
};

} // namespace Renderlib::Desc
