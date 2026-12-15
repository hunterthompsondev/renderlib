#pragma once

#include <renderlib/rhi/types/InstanceTypes.hpp>

namespace Renderlib::Desc
{

struct InstanceCreateInfo
{
    Type::Backend backend;
    bool debugMode;
};

} // namespace Renderlib::Desc
