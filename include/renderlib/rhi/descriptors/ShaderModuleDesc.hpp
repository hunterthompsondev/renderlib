#pragma once

#include <span>

namespace Renderlib::Desc
{

struct ShaderModuleDesc
{
    std::span<const std::byte> code;
};

} // namespace Renderlib::Desc
