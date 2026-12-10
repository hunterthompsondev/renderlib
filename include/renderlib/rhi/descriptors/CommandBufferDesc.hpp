#pragma once

#include <renderlib/rhi/resources/ResourceDefs.hpp>

namespace Renderlib::Desc
{

struct CommandBufferCreateInfo
{
    Resource::CommandPoolHandle pool;
};

} // namespace Renderlib::Desc
