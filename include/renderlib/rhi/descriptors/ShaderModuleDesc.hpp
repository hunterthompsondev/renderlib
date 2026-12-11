#pragma once

#include <span>

namespace Renderlib::Desc
{

struct ShaderModuleCreateInfo
{
    std::span<const std::byte> code;
};

} // namespace Renderlib::Desc
