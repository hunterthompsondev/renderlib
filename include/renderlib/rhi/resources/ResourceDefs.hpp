#pragma once

#include "Handles.hpp"

namespace Renderlib::Resource
{

// clang-format off
struct ShaderModuleTag; using ShaderModuleHandle = Handle<ShaderModuleTag>;
struct BufferTag; using BufferHandle = Handle<BufferTag>;
struct BindGroupPoolTag; using BindGroupPoolHandle = Handle<BindGroupPoolTag>;
struct BindGroupLayoutTag; using BindGroupLayoutHandle = Handle<BindGroupLayoutTag>;
struct BindGroupTag; using BindGroupHandle = Handle<BindGroupTag>;
struct PipelineLayoutTag; using PipelineLayoutHandle = Handle<PipelineLayoutTag>;
struct GraphicsPipelineTag; using GraphicsPipelineHandle= Handle<GraphicsPipelineTag>;
struct TextureTag; using TextureHandle = Handle<TextureTag>;
struct TextureViewTag; using TextureViewHandle = Handle<TextureViewTag>;
// clang-format on

} // namespace Renderlib::Resource
