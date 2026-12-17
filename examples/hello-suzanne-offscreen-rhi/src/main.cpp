#include <cstdint>
#include <cstdio>
#include <cstring>

#include <iostream>
#include <limits>
#include <memory>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <stb_image_write.h>

#include <renderlib/rhi/RHI.hpp>

#include "modelLoader.hpp"
#include "shaderLoader.hpp"

using namespace Renderlib::Type;
using namespace Renderlib::Object;
using namespace Renderlib::Desc;
using namespace Renderlib::Resource;

constexpr static uint32_t MAX_LIGHTS = 8;
constexpr static uint32_t fps = 60;
constexpr static uint32_t frameCount = 300; // 5 seconds

struct FrameData
{
    glm::mat4 view;
    glm::mat4 projection;
    glm::mat4 viewProjection;
    glm::vec3 cameraPosition;
    uint32_t time;
};

struct PointLight
{
    glm::vec3 position;
    float _pad;
    glm::vec3 color;
    float intensity;
};

struct LightData
{
    uint32_t lightCount;
    uint32_t _pad[3];
    PointLight lights[MAX_LIGHTS];
};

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
        .debugMode = true,
    });

    QueueFamilyQueryInfo queueFamily = instance->QueryQueueFamilies(adapter.handle)[0];
    QueueHandle queue = device->CreateQueue({.familyIndex = queueFamily.index, .queueIndex = 0});

    CommandPoolHandle commandPool = device->CreateCommandPool({.familyIndex = queueFamily.index, .transient = true});
    CommandBufferHandle commandBuffer = device->CreateCommandBuffer({.pool = commandPool});

    // Configure scene
    uint32_t outputWidth = 2048;
    uint32_t outputHeight = 2048;
    float camYaw = 0.0f;
    float camPitch = 0.0f;

    const auto &[vertices, indices] = LoadSuzanne();

    glm::vec3 cameraPos{-3.0f, 1.0f, 5.0f};
    glm::mat4 view = glm::lookAt(cameraPos, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 projection = glm::perspective(
        glm::radians(60.0f), static_cast<float>(outputWidth) / static_cast<float>(outputHeight), 0.1f, 100.0f);
    projection[1][1] *= -1.0f;

    FrameData frameData = {
        .view = view,
        .projection = projection,
        .viewProjection = projection * view,
        .cameraPosition = cameraPos,
        .time = 0,
    };

    // Configure lights
    LightData lightData = {
        .lightCount = 8,
        .lights =
            {
                {.position = {-3.0f, 1.0f, -3.0f}, .color = {0.6f, 0.02f, 0.08f}, .intensity = 12.0f},
                {.position = {-3.0f, 0.5f, 3.0f}, .color = {0.03f, 0.1f, 0.6f}, .intensity = 12.0f},
                {.position = {-2.0f, 4.0f, 0.0f}, .color = {0.35f, 0.4f, 0.55f}, .intensity = 4.0f},
                {.position = {-1.5f, -3.0f, 0.0f}, .color = {0.25f, 0.03f, 0.35f}, .intensity = 5.0f},
                {.position = {2.5f, 1.5f, -2.5f}, .color = {0.8f, 0.25f, 0.02f}, .intensity = 16.0f},
                {.position = {2.5f, 1.5f, 2.5f}, .color = {0.0f, 0.4f, 0.35f}, .intensity = 16.0f},
                {.position = {2.0f, 3.0f, 0.0f}, .color = {0.15f, 0.08f, 0.5f}, .intensity = 12.0f},
                {.position = {-2.0f, 0.8f, 0.8f}, .color = {0.9f, 0.7f, 0.5f}, .intensity = 0.8f},
            },
    };

    // Configure render targets
    TextureHandle renderTarget = device->CreateTexture({
        .type = TextureType::Texture2D,
        .usageFlags = TextureUsageFlags::ColorAttachment | TextureUsageFlags::TransferSrc,
        .format = Format::RGBA8Srgb,
        .memoryPropertyFlags = MemoryPropertyFlags::DeviceLocal,
        .extent3D = {outputWidth, outputHeight, 1},
        .mipLevels = 1,
        .arrayLayers = 1,
        .cubeCompatible = false,
    });
    TextureViewHandle renderTargetView = device->CreateTextureView({
        .sourceTexture = renderTarget,
        .type = TextureViewType::Texture2D,
        .aspectFlags = TextureAspectFlags::Color,
        .format = Format::RGBA8Srgb,
        .baseMipLevel = 0,
        .mipLevels = 1,
        .baseArrayLayer = 0,
        .arrayLayers = 1,
    });
    TextureHandle renderTargetDepth = device->CreateTexture({
        .type = TextureType::Texture2D,
        .usageFlags = TextureUsageFlags::DepthStencil,
        .format = Format::D32Float,
        .memoryPropertyFlags = MemoryPropertyFlags::DeviceLocal,
        .extent3D = {outputWidth, outputHeight, 1},
        .mipLevels = 1,
        .arrayLayers = 1,
        .cubeCompatible = false,
    });
    TextureViewHandle renderTargetViewDepth = device->CreateTextureView({
        .sourceTexture = renderTargetDepth,
        .type = TextureViewType::Texture2D,
        .aspectFlags = TextureAspectFlags::Depth,
        .format = Format::D32Float,
        .baseMipLevel = 0,
        .mipLevels = 1,
        .baseArrayLayer = 0,
        .arrayLayers = 1,
    });

    // Configure buffers
    BufferHandle vertexBuffer = device->CreateBuffer({
        .memoryPropertyFlags = MemoryPropertyFlags::HostVisible | MemoryPropertyFlags::HostCoherent,
        .bufferUsageFlags = BufferUsageFlags::Vertex,
        .size = vertices.size() * sizeof(Vertex),
    });
    void *vertexBufferMapped = device->Map(vertexBuffer);
    std::memcpy(vertexBufferMapped, vertices.data(), vertices.size() * sizeof(Vertex));
    device->Unmap(vertexBuffer);

    BufferHandle indexBuffer = device->CreateBuffer({
        .memoryPropertyFlags = MemoryPropertyFlags::HostVisible | MemoryPropertyFlags::HostCoherent,
        .bufferUsageFlags = BufferUsageFlags::Index,
        .size = indices.size() * sizeof(uint16_t),
    });
    void *indexBufferMapped = device->Map(indexBuffer);
    std::memcpy(indexBufferMapped, indices.data(), indices.size() * sizeof(uint16_t));
    device->Unmap(indexBuffer);

    BufferHandle frameDataBuffer = device->CreateBuffer({
        .memoryPropertyFlags = MemoryPropertyFlags::HostVisible | MemoryPropertyFlags::HostCoherent,
        .bufferUsageFlags = BufferUsageFlags::Uniform,
        .size = sizeof(FrameData),
    });
    void *frameDataBufferMapped = device->Map(frameDataBuffer);
    std::memcpy(frameDataBufferMapped, &frameData, sizeof(FrameData));

    BufferHandle lightDataBuffer = device->CreateBuffer({
        .memoryPropertyFlags = MemoryPropertyFlags::HostVisible | MemoryPropertyFlags::HostCoherent,
        .bufferUsageFlags = BufferUsageFlags::Storage,
        .size = sizeof(LightData),
    });
    void *lightDataBufferMapped = device->Map(lightDataBuffer);
    std::memcpy(lightDataBufferMapped, &lightData, sizeof(LightData));
    device->Unmap(lightDataBuffer);

    BufferHandle renderTargetOutput = device->CreateBuffer({
        .memoryPropertyFlags = MemoryPropertyFlags::HostVisible | MemoryPropertyFlags::HostCoherent,
        .bufferUsageFlags = BufferUsageFlags::TransferDst,
        .size = outputWidth * outputHeight * sizeof(uint32_t),
    });
    void *renderTargetOutputMapped = device->Map(renderTargetOutput);

    // Configure binds
    BindGroupPoolHandle bindGroupPool = device->CreateBindGroupPool();
    BindGroupLayoutHandle bindGroupLayout = device->CreateBindGroupLayout({
        .bindings =
            {
                {
                    .binding = 0,
                    .type = BindType::UniformBuffer,
                    .shaderStageFlags = ShaderStageFlags::Vertex | ShaderStageFlags::Fragment,
                    .count = 1,
                },
                {
                    .binding = 1,
                    .type = BindType::StorageBuffer,
                    .shaderStageFlags = ShaderStageFlags::Fragment,
                    .count = 1,
                },
            },
    });
    BindGroupHandle bindGroup = device->CreateBindGroup({
        .layout = bindGroupLayout,
        .pool = bindGroupPool,
    });
    device->WriteBindGroup({
        .bindGroup = bindGroup,
        .bindings =
            {
                {
                    .binding = 0,
                    .countIndex = 0,
                    .type = BindType::UniformBuffer,
                    .buffer = {frameDataBuffer},
                },
                {
                    .binding = 1,
                    .countIndex = 0,
                    .type = BindType::StorageBuffer,
                    .buffer = {lightDataBuffer},
                },
            },
    });

    // Configure pipeline
    const auto &[vertBytes, fragBytes] = loadShader();
    ShaderModuleHandle vertModule = device->CreateShaderModule({.code = vertBytes});
    ShaderModuleHandle fragModule = device->CreateShaderModule({.code = fragBytes});

    PipelineLayoutHandle graphicsPipelineLayout = device->CreatePipelineLayout({
        .bindGroups =
            {
                bindGroupLayout,
            },
        .pushConstantRanges = {},
    });
    GraphicsPipelineHandle graphicsPipeline = device->CreateGraphicsPipeline({
        .layout = graphicsPipelineLayout,
        .shaderStages =
            {
                {
                    .module = vertModule,
                    .stage = ShaderStageFlags::Vertex,
                    .entrypoint = "main",
                },
                {
                    .module = fragModule,
                    .stage = ShaderStageFlags::Fragment,
                    .entrypoint = "main",
                },
            },
        .inputAssembler =
            {
                .topology = PrimitiveTopology::TriangleList,
                .stride = sizeof(Vertex),
                .attributes =
                    {
                        {
                            // Position
                            .location = 0,
                            .offset = 0,
                            .format = Format::RGB32Float,
                        },
                        {
                            // Normal
                            .location = 1,
                            .offset = 12,
                            .format = Format::RGB32Float,
                        },
                        {
                            // UV
                            .location = 2,
                            .offset = 24,
                            .format = Format::RG32Float,
                        },
                    },
            },
        .rasterizer =
            {
                .depthClamp = false,
                .depthBias = false,
                .discard = false,
                .lineWidth = 1.0f,
                .polygonMode = PolygonMode::Fill,
                .cullModeFlags = CullModeFlags::None,
                .frontFace = FrontFace::CounterClockwise,
            },
        .depthAttachment =
            {
                .test = true,
                .write = true,
                .boundsTest = false,
                .stencilTest = false,
                .compareOp = CompareOp::Less,
                .format = Format::D32Float,
            },
        .colorAttachments =
            {
                .blendMode = BlendMode::Opaque,
                .formats = {Format::RGBA8Srgb},
            },
    });

    // Create fence
    FenceHandle fence = device->CreateFence({.startSignaled = false});

    // Configure ffmpeg
    FILE *ffmpeg = popen("ffmpeg -y -f rawvideo -pixel_format rgba -video_size 2048x2048 "
                         "-framerate 60 -i - -c:v libx264 -crf 18 -pix_fmt yuv420p output.mp4",
                         "w");
    if (!ffmpeg)
        throw std::runtime_error("could not start ffmpeg");

    // Render
    for (uint32_t i = 0; i < frameCount; i++)
    {
        frameData.time++;
        frameData.cameraPosition = frameData.cameraPosition + glm::vec3{0.0f, 0.05f, 0.0f};
        frameData.view =
            glm::lookAt(frameData.cameraPosition, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        std::memcpy(frameDataBufferMapped, &frameData, sizeof(FrameData));
        frameData.viewProjection = frameData.projection * frameData.view;
        // std::cout << frameData.cameraPosition.y << "\n";

        device->ResetCommandPool(commandPool);
        device->BeginRecording({.commandBuffer = commandBuffer});
        device->TextureLayoutTransition({
            .commandBuffer = commandBuffer,
            .texture = renderTarget,
            .oldLayout = TextureLayout::Undefined,
            .newLayout = TextureLayout::ColorAttachmentOptimal,
            .srcAccessFlags = TextureAccessFlags::None,
            .dstAccessFlags = TextureAccessFlags::ColorAttachmentWrite,
            .srcStage = PipelineStageFlags::TopOfPipe,
            .dstStage = PipelineStageFlags::ColorAttachmentOutput,
            .ascpectFlags = TextureAspectFlags::Color,
            .baseMipLevel = 0,
            .mipLevels = 1,
            .baseArrayLayer = 0,
            .arrayLayers = 1,
        });
        device->TextureLayoutTransition({
            .commandBuffer = commandBuffer,
            .texture = renderTargetDepth,
            .oldLayout = TextureLayout::Undefined,
            .newLayout = TextureLayout::DepthAttachmentOptimal,
            .srcAccessFlags = TextureAccessFlags::None,
            .dstAccessFlags = TextureAccessFlags::DepthStencilAttachmentWrite,
            .srcStage = PipelineStageFlags::TopOfPipe,
            .dstStage = PipelineStageFlags::EarlyFragmentTests,
            .ascpectFlags = TextureAspectFlags::Depth,
            .baseMipLevel = 0,
            .mipLevels = 1,
            .baseArrayLayer = 0,
            .arrayLayers = 1,
        });
        device->BeginRendering({
            .commandBuffer = commandBuffer,
            .extent = {outputWidth, outputHeight},
            .offset = {0, 0},
            .colorAttachments =
                {
                    {
                        .view = renderTargetView,
                        .loadOp = AttachmentLoadOp::Clear,
                        .storeOp = AttachmentStoreOp::Store,
                        .clear = {0.0030f, 0.0050f, 0.0050f, 1.0f},
                    },
                },
            .depthAttachment =
                {
                    .view = renderTargetViewDepth,
                    .loadOp = AttachmentLoadOp::Clear,
                    .storeOp = AttachmentStoreOp::DontCare,
                    .clear = 1.0f,
                },
        });
        device->SetViewport({
            .commandBuffer = commandBuffer,
            .extent = {static_cast<float>(outputWidth), static_cast<float>(outputHeight)},
            .offset = {0.0f, 0.0f},
            .minDepth = 0.0f,
            .maxDepth = 1.0f,
        });
        device->SetScissor({
            .commandBuffer = commandBuffer,
            .extent = {outputWidth, outputHeight},
            .offset = {0, 0},
        });
        device->BindGraphicsPipeline({
            .commandBuffer = commandBuffer,
            .pipeline = graphicsPipeline,
        });
        device->BindBindGroupGraphics({
            .commandBuffer = commandBuffer,
            .bindGroup = bindGroup,
            .pipelineLayout = graphicsPipelineLayout,
            .index = 0,
        });
        device->BindVertexBuffer({
            .commandBuffer = commandBuffer,
            .buffer = vertexBuffer,
            .binding = 0,
            .offset = 0,
        });
        device->BindIndexBuffer({
            .commandBuffer = commandBuffer,
            .buffer = indexBuffer,
            .indexType = IndexType::UInt16,
            .offset = 0,
        });
        device->DrawIndexed({
            .commandBuffer = commandBuffer,
            .indexCount = static_cast<uint32_t>(indices.size()),
            .instanceCount = 1,
            .firstIndex = 0,
            .vertexOffset = 0,
            .firstInstance = 0,
        });
        device->EndRendering({.commandBuffer = commandBuffer});
        device->TextureLayoutTransition({
            .commandBuffer = commandBuffer,
            .texture = renderTarget,
            .oldLayout = TextureLayout::ColorAttachmentOptimal,
            .newLayout = TextureLayout::TransferSrcOptimal,
            .srcAccessFlags = TextureAccessFlags::ColorAttachmentWrite,
            .dstAccessFlags = TextureAccessFlags::TransferRead,
            .srcStage = PipelineStageFlags::ColorAttachmentOutput,
            .dstStage = PipelineStageFlags::Transfer,
            .ascpectFlags = TextureAspectFlags::Color,
            .baseMipLevel = 0,
            .mipLevels = 1,
            .baseArrayLayer = 0,
            .arrayLayers = 1,
        });
        device->TextureCopyToBuffer({
            .commandBuffer = commandBuffer,
            .texture = renderTarget,
            .buffer = renderTargetOutput,
            .textureLayout = TextureLayout::TransferSrcOptimal,
            .aspectFlags = TextureAspectFlags::Color,
            .extent3D = {outputWidth, outputHeight, 1},
            .offset3D = {0, 0, 0},
            .bufferOffset = 0,
            .rowLength = 0,
            .imageHeight = 0,
            .mipLevel = 0,
            .baseArrayLayer = 0,
            .arrayLayers = 1,
        });
        device->EndRecording({.commandBuffer = commandBuffer});
        device->QueueSubmit({
            .queue = queue,
            .fence = fence,
            .commandBuffers = {commandBuffer},
        });
        device->FenceWait({
            .fences = {fence},
            .waitForAll = true,
            .timeout = std::numeric_limits<uint64_t>::max(),
        });
        device->ResetFence(fence);

        std::fwrite(renderTargetOutputMapped, 1, outputWidth * outputHeight * 4, ffmpeg);
    }

    device->Unmap(frameDataBuffer);
    device->Unmap(renderTargetOutput);
    pclose(ffmpeg);

    // stbi_write_png("offscreen_output.png", outputWidth, outputHeight, 4, pixels.data(), outputWidth * 4);

    return 0;
}
