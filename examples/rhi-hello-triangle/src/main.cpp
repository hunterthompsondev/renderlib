#include <iostream>
#include <memory>
#include <vector>

#include <renderlib/rhi/RHI.hpp>

#include "renderlib/rhi/types/MemoryTypes.hpp"
#include "renderlib/rhi/types/PipelineTypes.hpp"
#include "renderlib/rhi/types/TextureTypes.hpp"
#include "utils.hpp"

using namespace Renderlib::Type;
using namespace Renderlib::Object;
using namespace Renderlib::Desc;
using namespace Renderlib::Resource;

int main()
{
    std::unique_ptr<Instance> instance = Instance::Create({.backend = Backend::Vulkan, .debugMode = true});
    AdapterQueryInfo adapter = instance->QueryAdapters()[0]; // Use first adapter for simplicity
    std::unique_ptr<Device> device = instance->CreateDevice({
        .adapter = adapter.handle,
        .queues =
            {
                {.familyIndex = 0, .priorites = {0.5f}}, // Graphics, Compute, Transfer
            },
    });
    QueueFamilyQueryInfo queueFamily = instance->QueryQueueFamilies(adapter.handle)[0];
    CommandPoolHandle commandPool = device->CreateCommandPool({.familyIndex = queueFamily.index, .transient = true});
    QueueHandle queue = device->CreateQueue({.familyIndex = queueFamily.index, .queueIndex = 0});
    CommandBufferHandle commandBuffer = device->CreateCommandBuffer({.pool = commandPool});

    std::vector<std::byte> fragBytecode = loadFile("resources/shaders/triangle.frag.spv");
    std::vector<std::byte> vertBytecode = loadFile("resources/shaders/triangle.vert.spv");

    ShaderModuleHandle fragModule = device->CreateShaderModule({.code = std::span(fragBytecode)});
    ShaderModuleHandle vertModule = device->CreateShaderModule({.code = std::span(vertBytecode)});

    BufferHandle uniformBuffer = device->CreateBuffer(
        {.memoryPropertyFlags = MemoryPropertyFlags::HostCoherent | MemoryPropertyFlags::HostVisible,
         .bufferUsageFlags = BufferUsageFlags::Uniform,
         .size = 1024});

    BufferHandle vertexBuffer = device->CreateBuffer({.memoryPropertyFlags = MemoryPropertyFlags::DeviceLocal,
                                                      .bufferUsageFlags = BufferUsageFlags::Vertex,
                                                      .size = 1024});

    BufferHandle indexBuffer = device->CreateBuffer({.memoryPropertyFlags = MemoryPropertyFlags::DeviceLocal,
                                                     .bufferUsageFlags = BufferUsageFlags::Index,
                                                     .size = 1024});
    BufferHandle textureBuffer = device->CreateBuffer({.memoryPropertyFlags = MemoryPropertyFlags::DeviceLocal,
                                                       .bufferUsageFlags = BufferUsageFlags::TransferDst,
                                                       .size = 1024 * 1024 * 4});

    BindGroupLayoutHandle bindGroupLayout = device->CreateBindGroupLayout({
        .bindings =
            {
                {
                    .binding = 0,
                    .type = BindType::UniformBuffer,
                    .shaderStageFlags = ShaderStageFlags::Vertex | ShaderStageFlags::Fragment,
                },
                {
                    .binding = 1,
                    .type = BindType::UniformBuffer,
                    .shaderStageFlags = ShaderStageFlags::Vertex,
                    .count = 2,
                },
            },
    });

    BindGroupPoolHandle bindGroupPool = device->CreateBindGroupPool();

    BindGroupHandle bindGroup = device->CreateBindGroup({.layout = bindGroupLayout, .pool = bindGroupPool});
    device->WriteBindGroup({
        .bindGroup = bindGroup,
        .bindings =
            {
                {
                    .binding = 0,
                    .type = BindType::UniformBuffer,
                    .buffer =
                        {
                            .handle = uniformBuffer,
                        },
                },
                {
                    .binding = 1,
                    .type = BindType::UniformBuffer,
                    .buffer =
                        {
                            .handle = uniformBuffer,
                        },
                },
                {
                    .binding = 1,
                    .countIndex = 1,
                    .type = BindType::UniformBuffer,
                    .buffer =
                        {
                            .handle = uniformBuffer,
                        },
                },
            },
    });

    PipelineLayoutHandle graphicsPipelineLayout = device->CreatePipelineLayout({
        .bindGroups = {bindGroupLayout},
        .pushConstantRanges =
            {
                {
                    .offset = 0,
                    .size = 16,
                    .shaderStageFlags = ShaderStageFlags::Vertex,
                },
                {
                    .offset = 0,
                    .size = 32,
                    .shaderStageFlags = ShaderStageFlags::Fragment,
                },
            },
    });

    GraphicsPipelineHandle graphicsPipeline = device->CreateGraphicsPipeline({
        .layout = graphicsPipelineLayout,
        .shaderStages =
            {
                {
                    .module = vertModule,
                    .stage = ShaderStageFlags::Vertex,
                },
                {
                    .module = fragModule,
                    .stage = ShaderStageFlags::Fragment,
                },
            },
        .inputAssembler =
            {
                .topology = PrimitiveTopology::TriangleList,
                .attributes =
                    {
                        {.location = 0, .offset = 0, .format = Format::RGB32Float},
                        {.location = 1, .offset = 12, .format = Format::RG32Float},
                        {.location = 2, .offset = 20, .format = Format::RGB32Float},
                    },
            },
    });

    TextureHandle texture =
        device->CreateTexture({.usageFlags = TextureUsageFlags::ColorAttachment | TextureUsageFlags::TransferSrc,
                               .width = 1024,
                               .height = 1024});
    TextureViewHandle textureView = device->CreateTextureView({.sourceTexture = texture});

    TextureHandle depthTexture = device->CreateTexture(
        {.usageFlags = TextureUsageFlags::DepthStencil, .format = Format::D32Float, .width = 1024, .height = 1024});
    TextureViewHandle depthTextureView = device->CreateTextureView(
        {.sourceTexture = depthTexture, .aspectFlags = TextureAspectFlags::Depth, .format = Format::D32Float});

    device->BeginRecording({.commandBuffer = commandBuffer});

    device->TextureLayoutTransition({.commandBuffer = commandBuffer,
                                     .texture = texture,
                                     .oldLayout = TextureLayout::Undefined,
                                     .newLayout = TextureLayout::ColorAttachmentOptimal,
                                     .srcAccessFlags = TextureAccessFlags::None,
                                     .dstAccessFlags = TextureAccessFlags::ColorAttachmentWrite,
                                     .srcStage = PipelineStageFlags::TopOfPipe,
                                     .dstStage = PipelineStageFlags::ColorAttachmentOutput,
                                     .ascpectFlags = TextureAspectFlags::Color});
    device->TextureLayoutTransition({.commandBuffer = commandBuffer,
                                     .texture = depthTexture,
                                     .oldLayout = TextureLayout::Undefined,
                                     .newLayout = TextureLayout::DepthAttachmentOptimal,
                                     .srcAccessFlags = TextureAccessFlags::None,
                                     .dstAccessFlags = TextureAccessFlags::DepthStencilAttachmentWrite,
                                     .srcStage = PipelineStageFlags::TopOfPipe,
                                     .dstStage = PipelineStageFlags::EarlyFragmentTests,
                                     .ascpectFlags = TextureAspectFlags::Depth});

    device->BeginRendering({
        .commandBuffer = commandBuffer,
        .width = 1024,
        .height = 1024,
        .colorAttachments =
            {
                {
                    .view = textureView,
                },
            },
        .depthAttachment =
            {
                .view = depthTextureView,
            },
    });

    device->SetViewport({.commandBuffer = commandBuffer, .extentX = 1024.0f, .extentY = 1024.0f});
    device->SetScissor({.commandBuffer = commandBuffer, .extentX = 1024, .extentY = 1024});
    device->BindGraphicsPipeline({.commandBuffer = commandBuffer, .pipeline = graphicsPipeline});
    device->BindVertexBuffer({.commandBuffer = commandBuffer, .buffer = vertexBuffer, .binding = 0, .offset = 0});
    device->BindIndexBuffer({.commandBuffer = commandBuffer, .buffer = indexBuffer, .indexType = IndexType::UInt16});

    device->EndRendering({.commandBuffer = commandBuffer});

    device->TextureLayoutTransition({.commandBuffer = commandBuffer,
                                     .texture = texture,
                                     .oldLayout = TextureLayout::ColorAttachmentOptimal,
                                     .newLayout = TextureLayout::TransferSrcOptimal,
                                     .srcAccessFlags = TextureAccessFlags::ColorAttachmentWrite,
                                     .dstAccessFlags = TextureAccessFlags::TransferRead,
                                     .srcStage = PipelineStageFlags::ColorAttachmentOutput,
                                     .dstStage = PipelineStageFlags::Transfer,
                                     .ascpectFlags = TextureAspectFlags::Color});

    device->TextureCopyToBuffer({.commandBuffer = commandBuffer,
                                 .texture = texture,
                                 .buffer = textureBuffer,
                                 .textureLayout = TextureLayout::TransferSrcOptimal,
                                 .aspectFlags = TextureAspectFlags::Color,
                                 .extent = {1024, 1024, 1}});

    device->EndRecording({.commandBuffer = commandBuffer});

    FenceHandle fence = device->CreateFence({});

    device->QueueSubmit({.queue = queue, .fence = fence, .commandBuffers = {commandBuffer}});

    device->FenceWait({.fences = {fence}});

    return 0;
}
