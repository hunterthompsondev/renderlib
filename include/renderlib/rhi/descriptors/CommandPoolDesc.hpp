#pragma once

#include <cstdint>

namespace Renderlib::Desc
{

struct CommandPoolCreateInfo
{
    uint32_t familyIndex;
    bool transient = false;
};

} // namespace Renderlib::Desc
