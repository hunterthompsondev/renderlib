#pragma once

#include "renderlib/rhi/types/MiscTypes.hpp"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_raii.hpp>

#include <renderlib/rhi/types/Types.hpp>

namespace Renderlib
{

constexpr Type::AdapterType FromVk(vk::PhysicalDeviceType t)
{
    switch (t)
    {
    case vk::PhysicalDeviceType::eDiscreteGpu:
        return Type::AdapterType::Discrete;
    case vk::PhysicalDeviceType::eIntegratedGpu:
        return Type::AdapterType::Integrated;
    case vk::PhysicalDeviceType::eVirtualGpu:
        return Type::AdapterType::Virtual;
    case vk::PhysicalDeviceType::eCpu:
        return Type::AdapterType::Cpu;
    case vk::PhysicalDeviceType::eOther:
        return Type::AdapterType::Other;
    }

    return Type::AdapterType::Other;
}

constexpr vk::DescriptorType ToVk(Type::BindType t)
{
    switch (t)
    {
    case Type::BindType::UniformBuffer:
        return vk::DescriptorType::eUniformBuffer;
    case Type::BindType::StorageBuffer:
        return vk::DescriptorType::eStorageBuffer;
    }
}

constexpr vk::Format ToVk(Type::Format f)
{
    switch (f)
    {
    case Type::Format::Undefined:
        return vk::Format::eUndefined;

    case Type::Format::R8Unorm:
        return vk::Format::eR8Unorm;
    case Type::Format::RG8Unorm:
        return vk::Format::eR8G8Unorm;
    case Type::Format::RGBA8Unorm:
        return vk::Format::eR8G8B8A8Unorm;
    case Type::Format::RGBA8Srgb:
        return vk::Format::eR8G8B8A8Srgb;
    case Type::Format::BGRA8Unorm:
        return vk::Format::eB8G8R8A8Unorm;
    case Type::Format::BGRA8Srgb:
        return vk::Format::eB8G8R8A8Srgb;

    case Type::Format::R16Float:
        return vk::Format::eR16Sfloat;
    case Type::Format::RG16Float:
        return vk::Format::eR16G16Sfloat;
    case Type::Format::RGBA16Float:
        return vk::Format::eR16G16B16A16Sfloat;

    case Type::Format::R32Uint:
        return vk::Format::eR32Uint;
    case Type::Format::R32Float:
        return vk::Format::eR32Sfloat;
    case Type::Format::RG32Float:
        return vk::Format::eR32G32Sfloat;
    case Type::Format::RGB32Float:
        return vk::Format::eR32G32B32Sfloat;
    case Type::Format::RGBA32Float:
        return vk::Format::eR32G32B32A32Sfloat;

    case Type::Format::RG11B10Float:
        return vk::Format::eB10G11R11UfloatPack32;

    case Type::Format::D32Float:
        return vk::Format::eD32Sfloat;
    case Type::Format::D32FloatS8Uint:
        return vk::Format::eD32SfloatS8Uint;

    case Type::Format::BC7Unorm:
        return vk::Format::eBc7UnormBlock;
    case Type::Format::BC7Srgb:
        return vk::Format::eBc7SrgbBlock;
    }
}

constexpr Type::Format FromVk(vk::Format f)
{
    switch (f)
    {
    case vk::Format::eUndefined:
        return Type::Format::Undefined;

    case vk::Format::eR8Unorm:
        return Type::Format::R8Unorm;
    case vk::Format::eR8G8Unorm:
        return Type::Format::RG8Unorm;
    case vk::Format::eR8G8B8A8Unorm:
        return Type::Format::RGBA8Unorm;
    case vk::Format::eR8G8B8A8Srgb:
        return Type::Format::RGBA8Srgb;
    case vk::Format::eB8G8R8A8Unorm:
        return Type::Format::BGRA8Unorm;
    case vk::Format::eB8G8R8A8Srgb:
        return Type::Format::BGRA8Srgb;

    case vk::Format::eR16Sfloat:
        return Type::Format::R16Float;
    case vk::Format::eR16G16Sfloat:
        return Type::Format::RG16Float;
    case vk::Format::eR16G16B16A16Sfloat:
        return Type::Format::RGBA16Float;

    case vk::Format::eR32Uint:
        return Type::Format::R32Uint;
    case vk::Format::eR32Sfloat:
        return Type::Format::R32Float;
    case vk::Format::eR32G32Sfloat:
        return Type::Format::RG32Float;
    case vk::Format::eR32G32B32Sfloat:
        return Type::Format::RGB32Float;
    case vk::Format::eR32G32B32A32Sfloat:
        return Type::Format::RGBA32Float;

    case vk::Format::eB10G11R11UfloatPack32:
        return Type::Format::RG11B10Float;

    case vk::Format::eD32Sfloat:
        return Type::Format::D32Float;
    case vk::Format::eD32SfloatS8Uint:
        return Type::Format::D32FloatS8Uint;

    case vk::Format::eBc7UnormBlock:
        return Type::Format::BC7Unorm;
    case vk::Format::eBc7SrgbBlock:
        return Type::Format::BC7Srgb;

    default:
        break;
    }

    return Type::Format::Undefined;
}

constexpr vk::PrimitiveTopology ToVk(Type::PrimitiveTopology t)
{
    switch (t)
    {
    case Type::PrimitiveTopology::PointList:
        return vk::PrimitiveTopology::ePointList;
    case Type::PrimitiveTopology::LineList:
        return vk::PrimitiveTopology::eLineList;
    case Type::PrimitiveTopology::TriangleList:
        return vk::PrimitiveTopology::eTriangleList;
    }
}

constexpr Type::PrimitiveTopology FromVk(vk::PrimitiveTopology t)
{
    switch (t)
    {
    case vk::PrimitiveTopology::ePointList:
        return Type::PrimitiveTopology::PointList;
    case vk::PrimitiveTopology::eLineList:
        return Type::PrimitiveTopology::LineList;
    case vk::PrimitiveTopology::eTriangleList:
        return Type::PrimitiveTopology::TriangleList;
    default:
        break;
    }

    return Type::PrimitiveTopology::TriangleList;
}

constexpr vk::PolygonMode ToVk(Type::PolygonMode m)
{
    switch (m)
    {
    case Type::PolygonMode::Fill:
        return vk::PolygonMode::eFill;
    case Type::PolygonMode::Line:
        return vk::PolygonMode::eLine;
    case Type::PolygonMode::Point:
        return vk::PolygonMode::ePoint;
    }
}

constexpr Type::PolygonMode FromVk(vk::PolygonMode m)
{
    switch (m)
    {
    case vk::PolygonMode::eFill:
        return Type::PolygonMode::Fill;
    case vk::PolygonMode::eLine:
        return Type::PolygonMode::Line;
    case vk::PolygonMode::ePoint:
        return Type::PolygonMode::Point;
    default:
        break;
    }

    return Type::PolygonMode::Fill;
}

constexpr vk::FrontFace ToVk(Type::FrontFace f)
{
    switch (f)
    {
    case Type::FrontFace::CounterClockwise:
        return vk::FrontFace::eCounterClockwise;
    case Type::FrontFace::Clockwise:
        return vk::FrontFace::eClockwise;
    }
}

constexpr Type::FrontFace FromVk(vk::FrontFace f)
{
    switch (f)
    {
    case vk::FrontFace::eCounterClockwise:
        return Type::FrontFace::CounterClockwise;
    case vk::FrontFace::eClockwise:
        return Type::FrontFace::Clockwise;
    }

    return Type::FrontFace::CounterClockwise;
}

constexpr vk::CompareOp ToVk(Type::CompareOp op)
{
    switch (op)
    {
    case Type::CompareOp::Always:
        return vk::CompareOp::eAlways;
    case Type::CompareOp::Equal:
        return vk::CompareOp::eEqual;
    case Type::CompareOp::Greater:
        return vk::CompareOp::eGreater;
    case Type::CompareOp::Less:
        return vk::CompareOp::eLess;
    }
}

constexpr Type::CompareOp FromVk(vk::CompareOp op)
{
    switch (op)
    {
    case vk::CompareOp::eAlways:
        return Type::CompareOp::Always;
    case vk::CompareOp::eEqual:
        return Type::CompareOp::Equal;
    case vk::CompareOp::eGreater:
        return Type::CompareOp::Greater;
    case vk::CompareOp::eLess:
        return Type::CompareOp::Less;
    default:
        break;
    }

    return Type::CompareOp::Always;
}

constexpr vk::ImageType ToVk(Type::TextureType t)
{
    switch (t)
    {
    case Type::TextureType::Texture1D:
        return vk::ImageType::e1D;
    case Type::TextureType::Texture2D:
        return vk::ImageType::e2D;
    case Type::TextureType::Texture3D:
        return vk::ImageType::e3D;
    }

    return vk::ImageType::e2D;
}

constexpr Type::TextureType FromVk(vk::ImageType t)
{
    switch (t)
    {
    case vk::ImageType::e1D:
        return Type::TextureType::Texture1D;
    case vk::ImageType::e2D:
        return Type::TextureType::Texture2D;
    case vk::ImageType::e3D:
        return Type::TextureType::Texture3D;
    default:
        break;
    }

    return Type::TextureType::Texture2D;
}

constexpr vk::ImageViewType ToVk(Type::TextureViewType t)
{
    switch (t)
    {
    case Type::TextureViewType::Texture1D:
        return vk::ImageViewType::e1D;
    case Type::TextureViewType::Texture2D:
        return vk::ImageViewType::e2D;
    case Type::TextureViewType::Texture3D:
        return vk::ImageViewType::e3D;
    case Type::TextureViewType::TextureCube:
        return vk::ImageViewType::eCube;
    case Type::TextureViewType::Texture1DArray:
        return vk::ImageViewType::e1DArray;
    case Type::TextureViewType::Texture2DArray:
        return vk::ImageViewType::e2DArray;
    case Type::TextureViewType::TextureCubeArray:
        return vk::ImageViewType::eCubeArray;
    }

    return vk::ImageViewType::e2D;
}

constexpr Type::TextureViewType FromVk(vk::ImageViewType t)
{
    switch (t)
    {
    case vk::ImageViewType::e1D:
        return Type::TextureViewType::Texture1D;
    case vk::ImageViewType::e2D:
        return Type::TextureViewType::Texture2D;
    case vk::ImageViewType::e3D:
        return Type::TextureViewType::Texture3D;
    case vk::ImageViewType::eCube:
        return Type::TextureViewType::TextureCube;
    case vk::ImageViewType::e1DArray:
        return Type::TextureViewType::Texture1DArray;
    case vk::ImageViewType::e2DArray:
        return Type::TextureViewType::Texture2DArray;
    case vk::ImageViewType::eCubeArray:
        return Type::TextureViewType::TextureCubeArray;
    }
}

constexpr vk::AttachmentStoreOp ToVk(Type::AttachmentStoreOp t)
{
    switch (t)
    {
    case Type::AttachmentStoreOp::Store:
        return vk::AttachmentStoreOp::eStore;
    case Type::AttachmentStoreOp::DontCare:
        return vk::AttachmentStoreOp::eDontCare;
    }

    return vk::AttachmentStoreOp::eDontCare;
}

constexpr Type::AttachmentStoreOp FromVk(vk::AttachmentStoreOp t)
{
    switch (t)
    {
    case vk::AttachmentStoreOp::eStore:
        return Type::AttachmentStoreOp::Store;
    case vk::AttachmentStoreOp::eDontCare:
        return Type::AttachmentStoreOp::DontCare;
    default:
        break;
    }

    return Type::AttachmentStoreOp::DontCare;
}

constexpr vk::AttachmentLoadOp ToVk(Type::AttachmentLoadOp t)
{
    switch (t)
    {
    case Type::AttachmentLoadOp::Load:
        return vk::AttachmentLoadOp::eLoad;
    case Type::AttachmentLoadOp::Clear:
        return vk::AttachmentLoadOp::eClear;
    case Type::AttachmentLoadOp::DontCare:
        return vk::AttachmentLoadOp::eDontCare;
    }

    return vk::AttachmentLoadOp::eDontCare;
}

constexpr Type::AttachmentLoadOp FromVk(vk::AttachmentLoadOp t)
{
    switch (t)
    {
    case vk::AttachmentLoadOp::eLoad:
        return Type::AttachmentLoadOp::Load;
    case vk::AttachmentLoadOp::eClear:
        return Type::AttachmentLoadOp::Clear;
    case vk::AttachmentLoadOp::eDontCare:
        return Type::AttachmentLoadOp::DontCare;
    default:
        break;
    }

    return Type::AttachmentLoadOp::DontCare;
}

constexpr vk::ImageLayout ToVk(Type::TextureLayout t)
{
    switch (t)
    {
    case Type::TextureLayout::ColorAttachmentOptimal:
        return vk::ImageLayout::eColorAttachmentOptimal;
    case Type::TextureLayout::DepthAttachmentOptimal:
        return vk::ImageLayout::eDepthAttachmentOptimal;
    case Type::TextureLayout::TransferDstOptimal:
        return vk::ImageLayout::eTransferDstOptimal;
    case Type::TextureLayout::TransferSrcOptimal:
        return vk::ImageLayout::eTransferSrcOptimal;
    case Type::TextureLayout::PresentSrcKHR:
        return vk::ImageLayout::ePresentSrcKHR;
    case Type::TextureLayout::Undefined:
        return vk::ImageLayout::eUndefined;
    }

    return vk::ImageLayout::eUndefined;
}

constexpr vk::IndexType ToVk(Type::IndexType t)
{
    switch (t)
    {
    case Type::IndexType::UInt16:
        return vk::IndexType::eUint16;
    case Type::IndexType::UInt32:
        return vk::IndexType::eUint32;
    }

    return vk::IndexType::eUint16;
}

} // namespace Renderlib
