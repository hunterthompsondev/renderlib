#pragma once

#include <renderlib/rhi/descriptors/BindGroupDesc.hpp>
#include <renderlib/rhi/descriptors/BindGroupLayoutDesc.hpp>
#include <renderlib/rhi/descriptors/BufferDesc.hpp>
#include <renderlib/rhi/descriptors/CommandBufferDesc.hpp>
#include <renderlib/rhi/descriptors/CommandPoolDesc.hpp>
#include <renderlib/rhi/descriptors/DeviceDesc.hpp>
#include <renderlib/rhi/descriptors/DrawDesc.hpp>
#include <renderlib/rhi/descriptors/DynamicRenderingDesc.hpp>
#include <renderlib/rhi/descriptors/FenceDesc.hpp>
#include <renderlib/rhi/descriptors/PipelineDesc.hpp>
#include <renderlib/rhi/descriptors/QueueDesc.hpp>
#include <renderlib/rhi/descriptors/QueueFamilyDesc.hpp>
#include <renderlib/rhi/descriptors/RecordingDesc.hpp>
#include <renderlib/rhi/descriptors/RenderingDesc.hpp>
#include <renderlib/rhi/descriptors/ShaderModuleDesc.hpp>
#include <renderlib/rhi/descriptors/TextureDesc.hpp>
#include <renderlib/rhi/resources/ResourceDefs.hpp>

namespace Renderlib::Object
{
class Device
{
  public:
    Device(const Desc::DeviceCreateInfo &info);
    virtual ~Device() = default;

    Device(const Device &) = delete;
    Device &operator=(const Device &) = delete;
    Device(Device &) = delete;
    Device &operator=(Device &) = delete;

    virtual Resource::CommandPoolHandle CreateCommandPool(const Desc::CommandPoolCreateInfo &info) = 0;
    virtual void DestroyCommandPool(Resource::CommandPoolHandle handle) = 0;
    virtual void ResetCommandPool(Resource::CommandPoolHandle handle) = 0;

    virtual Resource::CommandBufferHandle CreateCommandBuffer(const Desc::CommandBufferCreateInfo &info) = 0;
    virtual void DestroyCommandBuffer(Resource::CommandBufferHandle handle) = 0;

    virtual Resource::QueueHandle CreateQueue(const Desc::QueueCreateInfo &info) = 0;
    virtual void DestroyQueue(Resource::QueueHandle handle) = 0;
    virtual void QueueSubmit(const Desc::QueueSubmitInfo &info) = 0;

    virtual Resource::ShaderModuleHandle CreateShaderModule(const Desc::ShaderModuleCreateInfo &info) = 0;
    virtual void DestroyShaderModule(Resource::ShaderModuleHandle handle) = 0;

    virtual Resource::BufferHandle CreateBuffer(const Desc::BufferCreateInfo &info) = 0;
    virtual void DestroyBuffer(Resource::BufferHandle handle) = 0;
    virtual void *Map(Resource::BufferHandle handle) = 0;
    virtual void Unmap(Resource::BufferHandle handle) = 0;
    virtual void Flush(Resource::BufferHandle handle, uint64_t offset, uint64_t size) = 0;
    virtual void Invalidate(Resource::BufferHandle handle, uint64_t offset, uint64_t size) = 0;
    virtual void BindVertexBuffer(const Desc::BindVertexBufferInfo &info) = 0;
    virtual void BindIndexBuffer(const Desc::BindIndexBufferInfo &info) = 0;

    virtual Resource::BindGroupPoolHandle CreateBindGroupPool() = 0;
    virtual void DestroyBindGroupPool(Resource::BindGroupPoolHandle handle) = 0;
    virtual void ResetBindGroupPool(Resource::BindGroupPoolHandle handle) = 0;
    virtual void BindBindGroupGraphics(const Desc::BindBindGroupGraphicsInfo &info) = 0;

    virtual Resource::BindGroupLayoutHandle CreateBindGroupLayout(const Desc::BindGroupLayoutCreateInfo &info) = 0;
    virtual void DestroyBindGroupLayout(Resource::BindGroupLayoutHandle handle) = 0;

    virtual Resource::BindGroupHandle CreateBindGroup(const Desc::BindGroupCreateInfo &info) = 0;
    virtual void DestroyBindGroup(Resource::BindGroupHandle handle) = 0;
    virtual void WriteBindGroup(const Desc::BindGroupWriteInfo &info) = 0;

    virtual Resource::PipelineLayoutHandle CreatePipelineLayout(const Desc::PipelineLayoutCreateInfo &info) = 0;
    virtual void DestroyPipelineLayout(Resource::PipelineLayoutHandle handle) = 0;
    virtual Resource::GraphicsPipelineHandle CreateGraphicsPipeline(const Desc::GraphicsPipelineCreateInfo &info) = 0;
    virtual void DestroyGraphicsPipeline(Resource::GraphicsPipelineHandle handle) = 0;
    virtual void BindGraphicsPipeline(const Desc::BindGraphicsPipelineInfo &info) = 0;

    virtual Resource::TextureHandle CreateTexture(const Desc::TextureCreateInfo &info) = 0;
    virtual void DestroyTexture(Resource::TextureHandle handle) = 0;
    virtual Resource::TextureViewHandle CreateTextureView(const Desc::TextureViewCreateInfo &info) = 0;
    virtual void DestroyTextureView(Resource::TextureViewHandle handle) = 0;
    virtual void TextureLayoutTransition(const Desc::TextureLayoutTransitionInfo &info) = 0;
    virtual void TextureCopyToBuffer(const Desc::TextureCopyToBufferInfo &info) = 0;

    virtual Resource::FenceHandle CreateFence(const Desc::FenceCreateInfo &info) = 0;
    virtual void DestroyFence(Resource::FenceHandle handle) = 0;
    virtual void FenceWait(const Desc::FenceWaitInfo &info) = 0;
    virtual void ResetFence(Resource::FenceHandle handle) = 0;

    virtual void BeginRendering(const Desc::BeginRenderingInfo &info) = 0;
    virtual void EndRendering(const Desc::EndRenderingInfo &info) = 0;

    virtual void BeginRecording(const Desc::BeginRecordingInfo &info) = 0;
    virtual void EndRecording(const Desc::EndRecordingInfo &info) = 0;

    virtual void SetViewport(const Desc::SetViewportInfo &info) = 0;
    virtual void SetScissor(const Desc::SetScissorInfo &info) = 0;

    virtual void Draw(const Desc::DrawInfo &info) = 0;
    virtual void DrawIndexed(const Desc::DrawIndexedInfo &info) = 0;
};

} // namespace Renderlib::Object
