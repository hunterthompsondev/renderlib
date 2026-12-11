#pragma once

#include "renderlib/rhi/types/MemoryTypes.hpp"
#include "renderlib/rhi/types/PipelineTypes.hpp"
#include "vulkan/vulkan.hpp"
#include <array>

#include <vulkan/vulkan_raii.hpp>

#include <renderlib/rhi/types/Types.hpp>

template <typename VkBits, typename RhiEnum> struct FlagPair
{
    VkBits vk;
    RhiEnum rhi;
};

// Vulkan -> RHI: set the RHI bit for every Vulkan bit that is present
template <typename VkBits, typename RhiEnum, size_t N>
constexpr RhiEnum FromVk(vk::Flags<VkBits> flags, const std::array<FlagPair<VkBits, RhiEnum>, N> &table)
{
    RhiEnum out{}; // zero value must be None
    for (const auto &p : table)
        if (flags & p.vk)
            out |= p.rhi;
    return out;
}

// RHI -> Vulkan: set the Vulkan bit for every RHI bit that is present
template <typename VkBits, typename RhiEnum, size_t N>
constexpr vk::Flags<VkBits> ToVk(RhiEnum flags, const std::array<FlagPair<VkBits, RhiEnum>, N> &table)
{
    vk::Flags<VkBits> out{};
    for (const auto &p : table)
        if (Any(flags & p.rhi))
            out |= p.vk;
    return out;
}

namespace Renderlib
{

constexpr std::array AdapterQueueFlagsTable = {
    FlagPair<vk::QueueFlagBits, Type::AdapterQueueFlags>{vk::QueueFlagBits::eGraphics,
                                                         Type::AdapterQueueFlags::Graphics},
    FlagPair<vk::QueueFlagBits, Type::AdapterQueueFlags>{vk::QueueFlagBits::eCompute, Type::AdapterQueueFlags::Compute},
    FlagPair<vk::QueueFlagBits, Type::AdapterQueueFlags>{vk::QueueFlagBits::eTransfer,
                                                         Type::AdapterQueueFlags::Transfer},
};

inline Type::AdapterQueueFlags FromVk(vk::QueueFlags f)
{
    Type::AdapterQueueFlags c = FromVk(f, AdapterQueueFlagsTable);
    // Spec: graphics and compute families implicitly support transfer
    if (Any(c & (Type::AdapterQueueFlags::Graphics | Type::AdapterQueueFlags::Compute)))
        c |= Type::AdapterQueueFlags::Transfer;
    return c;
}

constexpr std::array MemoryPropertyFlagsTable = {
    FlagPair<vk::MemoryPropertyFlagBits, Type::MemoryPropertyFlags>{vk::MemoryPropertyFlagBits::eDeviceLocal,
                                                                    Type::MemoryPropertyFlags::DeviceLocal},
    FlagPair<vk::MemoryPropertyFlagBits, Type::MemoryPropertyFlags>{vk::MemoryPropertyFlagBits::eHostVisible,
                                                                    Type::MemoryPropertyFlags::HostVisible},
    FlagPair<vk::MemoryPropertyFlagBits, Type::MemoryPropertyFlags>{vk::MemoryPropertyFlagBits::eHostCoherent,
                                                                    Type::MemoryPropertyFlags::HostCoherent},
    FlagPair<vk::MemoryPropertyFlagBits, Type::MemoryPropertyFlags>{vk::MemoryPropertyFlagBits::eHostCached,
                                                                    Type::MemoryPropertyFlags::HostCached},
};

inline Type::MemoryPropertyFlags FromVk(vk::MemoryPropertyFlags f)
{
    return FromVk(f, MemoryPropertyFlagsTable);
}
inline vk::MemoryPropertyFlags ToVk(Type::MemoryPropertyFlags f)
{
    return ToVk(f, MemoryPropertyFlagsTable);
}

constexpr std::array BufferUsageFlagsTable = {
    FlagPair<vk::BufferUsageFlagBits, Type::BufferUsageFlags>{vk::BufferUsageFlagBits::eTransferSrc,
                                                              Type::BufferUsageFlags::TransferSrc},

    FlagPair<vk::BufferUsageFlagBits, Type::BufferUsageFlags>{vk::BufferUsageFlagBits::eTransferDst,
                                                              Type::BufferUsageFlags::TransferDst},

    FlagPair<vk::BufferUsageFlagBits, Type::BufferUsageFlags>{vk::BufferUsageFlagBits::eVertexBuffer,
                                                              Type::BufferUsageFlags::Vertex},

    FlagPair<vk::BufferUsageFlagBits, Type::BufferUsageFlags>{vk::BufferUsageFlagBits::eIndexBuffer,
                                                              Type::BufferUsageFlags::Index},

    FlagPair<vk::BufferUsageFlagBits, Type::BufferUsageFlags>{vk::BufferUsageFlagBits::eUniformBuffer,
                                                              Type::BufferUsageFlags::Uniform},

    FlagPair<vk::BufferUsageFlagBits, Type::BufferUsageFlags>{vk::BufferUsageFlagBits::eStorageBuffer,
                                                              Type::BufferUsageFlags::Storage},
};

inline Type::BufferUsageFlags FromVk(vk::BufferUsageFlags f)
{
    return FromVk(f, BufferUsageFlagsTable);
}
inline vk::BufferUsageFlags ToVk(Type::BufferUsageFlags f)
{
    return ToVk(f, BufferUsageFlagsTable);
}

constexpr std::array ShaderStageFlagsTable = {
    FlagPair<vk::ShaderStageFlagBits, Type::ShaderStageFlags>{vk::ShaderStageFlagBits::eVertex,
                                                              Type::ShaderStageFlags::Vertex},
    FlagPair<vk::ShaderStageFlagBits, Type::ShaderStageFlags>{vk::ShaderStageFlagBits::eFragment,
                                                              Type::ShaderStageFlags::Fragment},
    FlagPair<vk::ShaderStageFlagBits, Type::ShaderStageFlags>{vk::ShaderStageFlagBits::eCompute,
                                                              Type::ShaderStageFlags::Compute},
};

inline Type::ShaderStageFlags FromVk(vk::ShaderStageFlags f)
{
    return FromVk(f, ShaderStageFlagsTable);
}
inline vk::ShaderStageFlags ToVk(Type::ShaderStageFlags f)
{
    return ToVk(f, ShaderStageFlagsTable);
}

constexpr std::array CullModeFlagsTable = {
    FlagPair<vk::CullModeFlagBits, Type::CullModeFlags>{vk::CullModeFlagBits::eBack, Type::CullModeFlags::Back},
    FlagPair<vk::CullModeFlagBits, Type::CullModeFlags>{vk::CullModeFlagBits::eFront, Type::CullModeFlags::Front},
    FlagPair<vk::CullModeFlagBits, Type::CullModeFlags>{vk::CullModeFlagBits::eNone, Type::CullModeFlags::None},
};

inline Type::CullModeFlags FromVk(vk::CullModeFlags f)
{
    return FromVk(f, CullModeFlagsTable);
}
inline vk::CullModeFlags ToVk(Type::CullModeFlags f)
{
    return ToVk(f, CullModeFlagsTable);
}

constexpr std::array TextureUsageFlagsTable = {
    FlagPair<vk::ImageUsageFlagBits, Type::TextureUsageFlags>{vk::ImageUsageFlagBits::eSampled,
                                                              Type::TextureUsageFlags::Sampled},
    FlagPair<vk::ImageUsageFlagBits, Type::TextureUsageFlags>{vk::ImageUsageFlagBits::eColorAttachment,
                                                              Type::TextureUsageFlags::ColorAttachment},
    FlagPair<vk::ImageUsageFlagBits, Type::TextureUsageFlags>{vk::ImageUsageFlagBits::eDepthStencilAttachment,
                                                              Type::TextureUsageFlags::DepthStencil},
    FlagPair<vk::ImageUsageFlagBits, Type::TextureUsageFlags>{vk::ImageUsageFlagBits::eStorage,
                                                              Type::TextureUsageFlags::Storage},
    FlagPair<vk::ImageUsageFlagBits, Type::TextureUsageFlags>{vk::ImageUsageFlagBits::eTransferSrc,
                                                              Type::TextureUsageFlags::TransferSrc},
    FlagPair<vk::ImageUsageFlagBits, Type::TextureUsageFlags>{vk::ImageUsageFlagBits::eTransferDst,
                                                              Type::TextureUsageFlags::TransferDst},
};

inline Type::TextureUsageFlags FromVk(vk::ImageUsageFlags f)
{
    return FromVk(f, TextureUsageFlagsTable);
}
inline vk::ImageUsageFlags ToVk(Type::TextureUsageFlags f)
{
    return ToVk(f, TextureUsageFlagsTable);
}

constexpr std::array TextureAspectFlagsTable = {
    FlagPair<vk::ImageAspectFlagBits, Type::TextureAspectFlags>{vk::ImageAspectFlagBits::eColor,
                                                                Type::TextureAspectFlags::Color},
    FlagPair<vk::ImageAspectFlagBits, Type::TextureAspectFlags>{vk::ImageAspectFlagBits::eDepth,
                                                                Type::TextureAspectFlags::Depth},
    FlagPair<vk::ImageAspectFlagBits, Type::TextureAspectFlags>{vk::ImageAspectFlagBits::eStencil,
                                                                Type::TextureAspectFlags::Stencil},
};

inline Type::TextureAspectFlags FromVk(vk::ImageAspectFlags f)
{
    return FromVk(f, TextureAspectFlagsTable);
}
inline vk::ImageAspectFlags ToVk(Type::TextureAspectFlags f)
{
    return ToVk(f, TextureAspectFlagsTable);
}

} // namespace Renderlib
