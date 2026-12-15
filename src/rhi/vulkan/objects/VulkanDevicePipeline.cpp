#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

Resource::PipelineLayoutHandle VulkanDevice::CreatePipelineLayout(const Desc::PipelineLayoutCreateInfo &info)
{
    std::vector<vk::PushConstantRange> pushConstantRanges;
    pushConstantRanges.reserve(info.pushConstantRanges.size());
    for (const auto &range : info.pushConstantRanges)
    {
        vk::PushConstantRange vkRange{};
        vkRange.setOffset(range.offset).setSize(range.size).setStageFlags(ToVk(range.shaderStageFlags));

        pushConstantRanges.push_back(vkRange);
    }

    std::vector<vk::DescriptorSetLayout> descriptorSetLayouts;
    descriptorSetLayouts.reserve(info.bindGroups.size());
    for (const auto handle : info.bindGroups)
    {
        vk::DescriptorSetLayout set = m_descriptorSetLayoutPool.Get(handle)->layout;
        descriptorSetLayouts.push_back(set);
    }

    vk::PipelineLayoutCreateInfo layoutCI{};
    layoutCI.setSetLayouts(descriptorSetLayouts).setPushConstantRanges(pushConstantRanges);

    // Create pipeline layout
    vk::raii::PipelineLayout layout(m_device, layoutCI);

    return m_pipelineLayoutPool.Create({.layout = std::move(layout),
                                        .pushConstantRanges = pushConstantRanges,
                                        .descriptorSetLayouts = descriptorSetLayouts});
}

void VulkanDevice::DestroyPipelineLayout(Resource::PipelineLayoutHandle handle)
{
    m_pipelineLayoutPool.Destroy(handle);
}

Resource::GraphicsPipelineHandle VulkanDevice::CreateGraphicsPipeline(const Desc::GraphicsPipelineCreateInfo &info)
{
    // Shader stage config
    std::vector<vk::PipelineShaderStageCreateInfo> shaderStageCreateInfos;
    shaderStageCreateInfos.reserve(info.shaderStages.size());
    for (const auto &stageDesc : info.shaderStages)
    {
        vk::ShaderStageFlagBits stage =
            static_cast<vk::ShaderStageFlagBits>(static_cast<vk::ShaderStageFlags::MaskType>(ToVk(stageDesc.stage)));
        vk::ShaderModule module = m_shaderModulePool.Get(stageDesc.module)->module;

        vk::PipelineShaderStageCreateInfo stageCreateInfo{};
        stageCreateInfo.setStage(stage).setModule(module).setPName(stageDesc.entrypoint.data());

        shaderStageCreateInfos.push_back(stageCreateInfo);
    }

    // Input assembler
    vk::PrimitiveTopology topology = ToVk(info.inputAssembler.topology);

    vk::VertexInputBindingDescription vertexBindingDesc{};
    vertexBindingDesc.setBinding(0).setStride(info.inputAssembler.stride).setInputRate(vk::VertexInputRate::eVertex);

    std::vector<vk::VertexInputAttributeDescription> vertexAttributes;
    vertexAttributes.reserve(info.inputAssembler.attributes.size());
    for (const auto attribute : info.inputAssembler.attributes)
    {
        vk::Format format = ToVk(attribute.format);

        vk::VertexInputAttributeDescription attributeDesc{};
        attributeDesc.setLocation(attribute.location).setBinding(0).setFormat(format).setOffset(attribute.offset);

        vertexAttributes.push_back(attributeDesc);
    }

    vk::PipelineVertexInputStateCreateInfo vertexInputCreateInfo{};
    vertexInputCreateInfo.setVertexBindingDescriptions(vertexBindingDesc)
        .setVertexAttributeDescriptions(vertexAttributes);

    vk::PipelineInputAssemblyStateCreateInfo inputAssemblyCreateInfo{};
    inputAssemblyCreateInfo.setTopology(topology);

    // Rasterization
    vk::CullModeFlags cullMode = ToVk(info.rasterizer.cullModeFlags);
    vk::PolygonMode polygonMode = ToVk(info.rasterizer.polygonMode);
    vk::FrontFace frontFace = ToVk(info.rasterizer.frontFace);

    vk::PipelineViewportStateCreateInfo viewportStateCreateInfo{};
    viewportStateCreateInfo.setViewportCount(1).setScissorCount(1);

    vk::PipelineRasterizationStateCreateInfo rasterizer{};
    rasterizer.setDepthClampEnable(info.rasterizer.depthClamp)
        .setRasterizerDiscardEnable(info.rasterizer.discard)
        .setPolygonMode(polygonMode)
        .setCullMode(cullMode)
        .setFrontFace(frontFace)
        .setDepthBiasEnable(info.rasterizer.depthBias)
        .setLineWidth(info.rasterizer.lineWidth);

    vk::PipelineMultisampleStateCreateInfo multisampling{};
    multisampling.setRasterizationSamples(vk::SampleCountFlagBits::e1).setSampleShadingEnable(vk::False);

    // Attachments config
    vk::CompareOp depthCompareOp = ToVk(info.depthAttachment.compareOp);

    vk::PipelineDepthStencilStateCreateInfo depthStencilCreateInfo{};
    depthStencilCreateInfo.setDepthTestEnable(info.depthAttachment.test)
        .setDepthWriteEnable(info.depthAttachment.write)
        .setDepthCompareOp(depthCompareOp)
        .setDepthBoundsTestEnable(info.depthAttachment.boundsTest)
        .setStencilTestEnable(info.depthAttachment.stencilTest);

    vk::PipelineColorBlendAttachmentState colorBlendAttachmentState;
    colorBlendAttachmentState.setColorWriteMask(vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG |
                                                vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA);
    // TODO: find a better implementation
    switch (info.colorAttachments.blendMode)
    {
    case Type::BlendMode::Opaque:
        colorBlendAttachmentState.setBlendEnable(vk::False);
        break;

    case Type::BlendMode::Alpha:
        colorBlendAttachmentState.setBlendEnable(vk::True)
            .setSrcColorBlendFactor(vk::BlendFactor::eSrcAlpha)
            .setDstColorBlendFactor(vk::BlendFactor::eOneMinusSrcAlpha)
            .setColorBlendOp(vk::BlendOp::eAdd)
            .setSrcAlphaBlendFactor(vk::BlendFactor::eOne)
            .setDstAlphaBlendFactor(vk::BlendFactor::eZero)
            .setAlphaBlendOp(vk::BlendOp::eAdd);
        break;

    case Type::BlendMode::Additive:
        colorBlendAttachmentState.setBlendEnable(vk::True)
            .setSrcColorBlendFactor(vk::BlendFactor::eOne)
            .setDstColorBlendFactor(vk::BlendFactor::eOne)
            .setColorBlendOp(vk::BlendOp::eAdd)
            .setSrcAlphaBlendFactor(vk::BlendFactor::eOne)
            .setDstAlphaBlendFactor(vk::BlendFactor::eOne)
            .setAlphaBlendOp(vk::BlendOp::eAdd);
        break;

    default:
        colorBlendAttachmentState.setBlendEnable(vk::False);
        break;
    }

    std::vector<vk::PipelineColorBlendAttachmentState> colorBlendAttachmentStates(info.colorAttachments.formats.size(),
                                                                                  colorBlendAttachmentState);

    vk::PipelineColorBlendStateCreateInfo colorBlendInfo{};
    colorBlendInfo.setLogicOpEnable(vk::False)
        .setLogicOp(vk::LogicOp::eCopy)
        .setAttachments(colorBlendAttachmentStates);

    std::vector<vk::DynamicState> dynamicStates = {
        vk::DynamicState::eViewport,
        vk::DynamicState::eScissor,
    };

    vk::PipelineDynamicStateCreateInfo dynamicStateInfo{};
    dynamicStateInfo.setDynamicStates(dynamicStates);

    // Pipeline creation
    std::vector<vk::Format> colorFormats;
    colorFormats.reserve(info.colorAttachments.formats.size());
    for (Type::Format format : info.colorAttachments.formats)
    {
        colorFormats.push_back(ToVk(format));
    }

    vk::PipelineRenderingCreateInfo renderingCreateInfo{};
    // TODO: more elegant solution
    renderingCreateInfo.setColorAttachmentFormats(colorFormats)
        .setDepthAttachmentFormat(info.depthAttachment.format != Type::Format::Undefined
                                      ? ToVk(info.depthAttachment.format)
                                      : vk::Format::eUndefined)
        .setStencilAttachmentFormat(info.depthAttachment.format == Type::Format::D32FloatS8Uint
                                        ? ToVk(info.depthAttachment.format)
                                        : vk::Format::eUndefined);

    vk::PipelineLayout pipelineLayout = m_pipelineLayoutPool.Get(info.layout)->layout;

    vk::GraphicsPipelineCreateInfo pipelineCreateInfo{};
    pipelineCreateInfo.setStages(shaderStageCreateInfos)
        .setLayout(pipelineLayout)
        .setPVertexInputState(&vertexInputCreateInfo)
        .setPInputAssemblyState(&inputAssemblyCreateInfo)
        .setPViewportState(&viewportStateCreateInfo)
        .setPRasterizationState(&rasterizer)
        .setPMultisampleState(&multisampling)
        .setPDepthStencilState(&depthStencilCreateInfo)
        .setPColorBlendState(&colorBlendInfo)
        .setPDynamicState(&dynamicStateInfo)
        .setPNext(&renderingCreateInfo)
        .setSubpass(0);

    vk::raii::Pipeline pipeline(m_device, nullptr, pipelineCreateInfo);

    return m_graphicsPipelinePool.Create({.pipeline = std::move(pipeline)});
}

void VulkanDevice::DestroyGraphicsPipeline(Resource::GraphicsPipelineHandle handle)
{
    m_graphicsPipelinePool.Destroy(handle);
}

void VulkanDevice::BindGraphicsPipeline(const Desc::BindGraphicsPipelineInfo &info)
{
    vk::CommandBuffer commandBuffer = m_commandBufferPool.Get(info.commandBuffer)->buffer;
    vk::Pipeline pipeline = m_graphicsPipelinePool.Get(info.pipeline)->pipeline;

    commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, pipeline);
}

} // namespace Renderlib::Object
