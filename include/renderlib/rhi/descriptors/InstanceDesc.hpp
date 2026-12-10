#pragma once

#include <renderlib/rhi/types/InstanceTypes.hpp>

namespace Renderlib::Desc
{

struct InstanceCreateInfo
{
    Type::Backend backend = Type::Backend::Vulkan;
    bool debugMode = false;
};

} // namespace Renderlib::Desc
