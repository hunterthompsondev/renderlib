#include "VulkanDevice.hpp"

namespace Renderlib::Object
{

Resource::PipelineLayoutHandle VulkanDevice::CreatePipelineLayout(const Desc::PipelineLayoutDesc &desc)
{
    std::vector<vk::PushConstantRange> pushConstantRanges;
    pushConstantRanges.reserve(desc.pushConstantRanges.size());
    for (const auto &range : desc.pushConstantRanges)
    {
        vk::PushConstantRange vkRange{};
        vkRange.setOffset(range.offset).setSize(range.size).setStageFlags(ToVk(range.shaderStageFlags));

        pushConstantRanges.push_back(vkRange);
    }

    std::vector<vk::DescriptorSetLayout> descriptorSetLayouts;
    descriptorSetLayouts.reserve(desc.bindGroups.size());
    for (const auto handle : desc.bindGroups)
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

Resource::GraphicsPipelineHandle VulkanDevice::CreateGraphicsPipeline(const Desc::GraphicsPipelineDesc &desc)
{
    // Shader stage config
    std::vector<vk::PipelineShaderStageCreateInfo> shaderStageCreateInfos;
    shaderStageCreateInfos.reserve(desc.shaderStages.size());
    for (const auto &stageDesc : desc.shaderStages)
    {
        vk::ShaderStageFlagBits stage =
            static_cast<vk::ShaderStageFlagBits>(static_cast<vk::ShaderStageFlags::MaskType>(ToVk(stageDesc.stage)));
        vk::ShaderModule module = m_shaderModulePool.Get(stageDesc.module)->module;

        vk::PipelineShaderStageCreateInfo stageCreateInfo{};
        stageCreateInfo.setStage(stage).setModule(module).setPName(stageDesc.entrypoint.data());

        shaderStageCreateInfos.push_back(stageCreateInfo);
    }

    // Input assembler
    vk::PrimitiveTopology topology = ToVk(desc.vertexLayout.topology);

    vk::VertexInputBindingDescription vertexBindingDesc{};
    vertexBindingDesc.setBinding(0).setStride(desc.vertexLayout.stride).setInputRate(vk::VertexInputRate::eVertex);

    std::vector<vk::VertexInputAttributeDescription> vertexAttributes;
    vertexAttributes.reserve(desc.vertexLayout.attributes.size());
    for (const auto attribute : desc.vertexLayout.attributes)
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
    vk::CullModeFlags cullMode = ToVk(desc.rasterizer.cullModeFlags);
    vk::PolygonMode polygonMode = ToVk(desc.rasterizer.polygonMode);
    vk::FrontFace frontFace = ToVk(desc.rasterizer.frontFace);

    vk::PipelineViewportStateCreateInfo viewportStateCreateInfo{};
    viewportStateCreateInfo.setViewportCount(1).setScissorCount(1);

    vk::PipelineRasterizationStateCreateInfo rasterizer{};
    rasterizer.setDepthClampEnable(desc.rasterizer.depthClamp)
        .setRasterizerDiscardEnable(desc.rasterizer.discard)
        .setPolygonMode(polygonMode)
        .setCullMode(cullMode)
        .setFrontFace(frontFace)
        .setDepthBiasEnable(desc.rasterizer.depthBias)
        .setLineWidth(desc.rasterizer.lineWidth);

    vk::PipelineMultisampleStateCreateInfo multisampling{};
    multisampling.setRasterizationSamples(vk::SampleCountFlagBits::e1).setSampleShadingEnable(vk::False);

    // Attachments config
    vk::CompareOp depthCompareOp = ToVk(desc.depth.compareOp);

    vk::PipelineDepthStencilStateCreateInfo depthStencilCreateInfo{};
    depthStencilCreateInfo.setDepthTestEnable(desc.depth.test)
        .setDepthWriteEnable(desc.depth.write)
        .setDepthCompareOp(depthCompareOp)
        .setDepthBoundsTestEnable(desc.depth.boundsTest)
        .setStencilTestEnable(desc.depth.stencilTest);

    vk::PipelineColorBlendAttachmentState colorBlendAttachmentState;
    colorBlendAttachmentState.setColorWriteMask(vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG |
                                                vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA);
    // TODO: find a better implementation
    switch (desc.blendMode)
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

    std::vector<vk::PipelineColorBlendAttachmentState> colorBlendAttachmentStates(desc.colorFormats.size(),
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
    colorFormats.reserve(desc.colorFormats.size());
    for (Type::Format format : desc.colorFormats)
    {
        colorFormats.push_back(ToVk(format));
    }

    vk::PipelineRenderingCreateInfo renderingCreateInfo{};
    // TODO: more elegant solution
    renderingCreateInfo.setColorAttachmentFormats(colorFormats)
        .setDepthAttachmentFormat(desc.depthFormat != Type::Format::Undefined ? ToVk(desc.depthFormat)
                                                                              : vk::Format::eUndefined)
        .setStencilAttachmentFormat(desc.depthFormat == Type::Format::D32FloatS8Uint ? ToVk(desc.depthFormat)
                                                                                     : vk::Format::eUndefined);

    vk::PipelineLayout pipelineLayout = m_pipelineLayoutPool.Get(desc.layout)->layout;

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

} // namespace Renderlib::Object
