#pragma once

#include <renderlib/rhi/descriptors/BindGroupDesc.hpp>
#include <renderlib/rhi/descriptors/BindGroupLayoutDesc.hpp>
#include <renderlib/rhi/descriptors/BufferDesc.hpp>
#include <renderlib/rhi/descriptors/CommandBufferDesc.hpp>
#include <renderlib/rhi/descriptors/CommandPoolDesc.hpp>
#include <renderlib/rhi/descriptors/DeviceDesc.hpp>
#include <renderlib/rhi/descriptors/PipelineDesc.hpp>
#include <renderlib/rhi/descriptors/QueueDesc.hpp>
#include <renderlib/rhi/descriptors/QueueFamilyDesc.hpp>
#include <renderlib/rhi/descriptors/ShaderModuleDesc.hpp>
#include <renderlib/rhi/descriptors/TextureDesc.hpp>
#include <renderlib/rhi/resources/ResourceDefs.hpp>

namespace Renderlib::Object
{
class Device
{
  public:
    Device(const Desc::DeviceCreateInfo &desc);
    virtual ~Device() = default;

    Device(const Device &) = delete;
    Device &operator=(const Device &) = delete;
    Device(Device &) = delete;
    Device &operator=(Device &) = delete;

    // Resource Creation
    virtual Resource::CommandPoolHandle CreateCommandPool(const Desc::CommandPoolCreateInfo &info) = 0;

    virtual Resource::CommandBufferHandle CreateCommandBuffer(const Desc::CommandBufferCreateInfo &info) = 0;

    virtual Resource::QueueHandle CreateQueue(const Desc::QueueCreateInfo &info) = 0;

    virtual Resource::ShaderModuleHandle CreateShaderModule(const Desc::ShaderModuleDesc &desc) = 0;
    virtual void DestoryShaderModule(Resource::ShaderModuleHandle handle) = 0;

    virtual Resource::BufferHandle CreateBuffer(const Desc::BufferDesc &desc) = 0;
    virtual void DestroyBuffer(Resource::BufferHandle handle) = 0;
    virtual void *Map(Resource::BufferHandle handle) = 0;
    virtual void Unmap(Resource::BufferHandle handle) = 0;
    virtual void Flush(Resource::BufferHandle handle, uint64_t offset, uint64_t size) = 0;
    virtual void Invalidate(Resource::BufferHandle handle, uint64_t offset, uint64_t size) = 0;

    virtual Resource::BindGroupPoolHandle CreateBindGroupPool() = 0;
    virtual void DestroyBindGroupPool(Resource::BindGroupPoolHandle handle) = 0;
    virtual void ResetBindGroupPool(Resource::BindGroupPoolHandle handle) = 0;

    virtual Resource::BindGroupLayoutHandle CreateBindGroupLayout(const Desc::BindGroupLayoutDesc &desc) = 0;
    virtual void DestoryBindGroupLayout(Resource::BindGroupLayoutHandle handle) = 0;

    virtual Resource::BindGroupHandle CreateBindGroup(const Desc::BindGroupDesc &desc) = 0;
    virtual void DestoryBindGroup(Resource::BindGroupHandle handle) = 0;
    virtual void WriteBindGroup(const Desc::BindGroupWriteInfo &info) = 0;

    virtual Resource::PipelineLayoutHandle CreatePipelineLayout(const Desc::PipelineLayoutDesc &desc) = 0;
    virtual void DestroyPipelineLayout(Resource::PipelineLayoutHandle handle) = 0;
    virtual Resource::GraphicsPipelineHandle CreateGraphicsPipeline(const Desc::GraphicsPipelineDesc &desc) = 0;
    virtual void DestroyGraphicsPipeline(Resource::GraphicsPipelineHandle handle) = 0;

    virtual Resource::TextureHandle CreateTexture(const Desc::TextureDesc &desc) = 0;
    virtual void DestroyTexture(Resource::TextureHandle handle) = 0;
    virtual Resource::TextureViewHandle CreateTextureView(const Desc::TextureViewDesc &desc) = 0;
    virtual void DestroyTextureView(Resource::TextureViewHandle handle) = 0;
};

} // namespace Renderlib::Object
