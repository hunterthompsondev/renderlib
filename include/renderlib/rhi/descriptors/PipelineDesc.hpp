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
    std::string_view entrypoint;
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
    bool depthClamp;
    bool depthBias;
    bool discard;
    float lineWidth;
    Type::PolygonMode polygonMode;
    Type::CullModeFlags cullModeFlags;
    Type::FrontFace frontFace;
};

struct PipelineDepthAttachmentCreateInfo
{
    bool test;
    bool write;
    bool boundsTest;
    bool stencilTest;
    Type::CompareOp compareOp;
    Type::Format format;
};

struct PipelineColorAttachmentsCreateInfo
{
    Type::BlendMode blendMode;
    std::vector<Type::Format> formats;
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
