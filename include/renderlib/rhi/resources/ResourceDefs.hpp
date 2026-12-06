#pragma once

#include "Handles.hpp"

namespace Renderlib::Resource
{

// clang-format off
struct ShaderModuleTag; using ShaderModuleHandle = Handle<ShaderModuleTag>;
struct BufferTag; using BufferHandle = Handle<BufferTag>;
struct BindGroupPoolTag; using BindGroupPoolHandle = Handle<BindGroupPoolTag>;
// clang-format on

} // namespace Renderlib::Resource
