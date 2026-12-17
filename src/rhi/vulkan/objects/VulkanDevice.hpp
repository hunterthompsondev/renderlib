#pragma once

#include <vulkan/vulkan_raii.hpp>

#include <renderlib/rhi/objects/Device.hpp>
#include <renderlib/rhi/resources/ResourceDefs.hpp>
#include <renderlib/rhi/resources/ResourcePool.hpp>
#include <rhi/vulkan/resources/VulkanBuffer.hpp>
#include <rhi/vulkan/resources/VulkanCommandBuffer.hpp>
#include <rhi/vulkan/resources/VulkanCommandPool.hpp>
#include <rhi/vulkan/resources/VulkanDescriptorPool.hpp>
#include <rhi/vulkan/resources/VulkanDescriptorSet.hpp>
#include <rhi/vulkan/resources/VulkanDescriptorSetLayout.hpp>
#include <rhi/vulkan/resources/VulkanFence.hpp>
#include <rhi/vulkan/resources/VulkanPipeline.hpp>
#include <rhi/vulkan/resources/VulkanQueue.hpp>
#include <rhi/vulkan/resources/VulkanShaderModule.hpp>
#include <rhi/vulkan/resources/VulkanTexture.hpp>
#include <rhi/vulkan/utils/FromVkEnums.hpp>
#include <rhi/vulkan/utils/FromVkFlags.hpp>
#include <rhi/vulkan/utils/MemoryUtils.hpp>

#include "VulkanInstance.hpp"

// Maybe move to contstructor argument in the future.
static std::vector<const char *> debugDeviceExtentions = {};
static std::vector<const char *> deviceExtensions = {};

namespace Renderlib::Object
{
class VulkanDevice : public Device
{
  public:
    VulkanDevice(const Desc::DeviceCreateInfo &info, const VulkanInstance &instance,
                 const vk::raii::PhysicalDevice &physicalDevice);
    ~VulkanDevice() = default;

    VulkanDevice(const VulkanDevice &) = delete;
    VulkanDevice &operator=(const VulkanDevice &) = delete;
    VulkanDevice(VulkanDevice &) = delete;
    VulkanDevice &operator=(VulkanDevice &) = delete;

    Resource::CommandPoolHandle CreateCommandPool(const Desc::CommandPoolCreateInfo &info) override;
    void DestroyCommandPool(Resource::CommandPoolHandle handle) override;
    void ResetCommandPool(Resource::CommandPoolHandle handle) override;

    Resource::CommandBufferHandle CreateCommandBuffer(const Desc::CommandBufferCreateInfo &info) override;
    void DestroyCommandBuffer(Resource::CommandBufferHandle handle) override;

    Resource::QueueHandle CreateQueue(const Desc::QueueCreateInfo &info) override;
    void DestroyQueue(Resource::QueueHandle handle) override;
    void QueueSubmit(const Desc::QueueSubmitInfo &info) override;

    Resource::ShaderModuleHandle CreateShaderModule(const Desc::ShaderModuleCreateInfo &info) override;
    void DestroyShaderModule(Resource::ShaderModuleHandle handle) override;

    Resource::BufferHandle CreateBuffer(const Desc::BufferCreateInfo &info) override;
    void DestroyBuffer(Resource::BufferHandle handle) override;
    void *Map(Resource::BufferHandle handle) override;
    void Unmap(Resource::BufferHandle handle) override;
    void Flush(Resource::BufferHandle handle, uint64_t offset, uint64_t size) override;
    void Invalidate(Resource::BufferHandle handle, uint64_t offset, uint64_t size) override;
    void BindVertexBuffer(const Desc::BindVertexBufferInfo &info) override;
    void BindIndexBuffer(const Desc::BindIndexBufferInfo &info) override;

    Resource::BindGroupPoolHandle CreateBindGroupPool() override;
    void DestroyBindGroupPool(Resource::BindGroupPoolHandle handle) override;
    void ResetBindGroupPool(Resource::BindGroupPoolHandle handle) override;
    void BindBindGroupGraphics(const Desc::BindBindGroupGraphicsInfo &info) override;

    Resource::BindGroupLayoutHandle CreateBindGroupLayout(const Desc::BindGroupLayoutCreateInfo &info) override;
    void DestroyBindGroupLayout(Resource::BindGroupLayoutHandle handle) override;

    Resource::BindGroupHandle CreateBindGroup(const Desc::BindGroupCreateInfo &info) override;
    void DestroyBindGroup(Resource::BindGroupHandle handle) override;
    void WriteBindGroup(const Desc::BindGroupWriteInfo &info) override;

    Resource::PipelineLayoutHandle CreatePipelineLayout(const Desc::PipelineLayoutCreateInfo &info) override;
    void DestroyPipelineLayout(Resource::PipelineLayoutHandle handle) override;
    Resource::GraphicsPipelineHandle CreateGraphicsPipeline(const Desc::GraphicsPipelineCreateInfo &info) override;
    void DestroyGraphicsPipeline(Resource::GraphicsPipelineHandle handle) override;
    void BindGraphicsPipeline(const Desc::BindGraphicsPipelineInfo &info) override;

    Resource::TextureHandle CreateTexture(const Desc::TextureCreateInfo &info) override;
    void DestroyTexture(Resource::TextureHandle handle) override;
    Resource::TextureViewHandle CreateTextureView(const Desc::TextureViewCreateInfo &info) override;
    void DestroyTextureView(Resource::TextureViewHandle handle) override;
    void TextureLayoutTransition(const Desc::TextureLayoutTransitionInfo &info) override;
    void TextureCopyToBuffer(const Desc::TextureCopyToBufferInfo &info) override;

    Resource::FenceHandle CreateFence(const Desc::FenceCreateInfo &info) override;
    void DestroyFence(Resource::FenceHandle handle) override;
    void FenceWait(const Desc::FenceWaitInfo &info) override;
    void ResetFence(Resource::FenceHandle handle) override;

    void BeginRendering(const Desc::BeginRenderingInfo &info) override;
    void EndRendering(const Desc::EndRenderingInfo &info) override;

    void BeginRecording(const Desc::BeginRecordingInfo &info) override;
    void EndRecording(const Desc::EndRecordingInfo &info) override;

    void SetViewport(const Desc::SetViewportInfo &info) override;
    void SetScissor(const Desc::SetScissorInfo &info) override;

    void Draw(const Desc::DrawInfo &info) override;
    void DrawIndexed(const Desc::DrawIndexedInfo &info) override;

  private:
    vk::raii::Device m_device = nullptr;

    const VulkanInstance *m_instance;
    const vk::raii::PhysicalDevice m_physicalDevice;

    // Resource pools
    Resource::ResourcePool<Resource::VulkanCommandPool, Resource::CommandPoolTag> m_commandPoolPool;
    Resource::ResourcePool<Resource::VulkanCommandBuffer, Resource::CommandBufferTag> m_commandBufferPool;
    Resource::ResourcePool<Resource::VulkanQueue, Resource::QueueTag> m_queuePool;
    Resource::ResourcePool<Resource::VulkanShaderModule, Resource::ShaderModuleTag> m_shaderModulePool;
    Resource::ResourcePool<Resource::VulkanBuffer, Resource::BufferTag> m_bufferPool;
    Resource::ResourcePool<Resource::VulkanDescriptorPool, Resource::BindGroupPoolTag> m_descriptorPoolPool;
    Resource::ResourcePool<Resource::VulkanDescriptorSetLayout, Resource::BindGroupLayoutTag> m_descriptorSetLayoutPool;
    Resource::ResourcePool<Resource::VulkanDescriptorSet, Resource::BindGroupTag> m_descriptorSetPool;
    Resource::ResourcePool<Resource::VulkanPipelineLayout, Resource::PipelineLayoutTag> m_pipelineLayoutPool;
    Resource::ResourcePool<Resource::VulkanGraphicsPipeline, Resource::GraphicsPipelineTag> m_graphicsPipelinePool;
    Resource::ResourcePool<Resource::VulkanTexture, Resource::TextureTag> m_texturePool;
    Resource::ResourcePool<Resource::VulkanTextureView, Resource::TextureViewTag> m_textureViewPool;
    Resource::ResourcePool<Resource::VulkanFence, Resource::FenceTag> m_fencePool;
};

} // namespace Renderlib::Object
