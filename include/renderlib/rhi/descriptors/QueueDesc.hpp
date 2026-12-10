#pragma once

#include <cstdint>

namespace Renderlib::Desc
{

struct QueueCreateInfo
{
    uint32_t familyIndex;
    uint32_t queueIndex;
};

} // namespace Renderlib::Desc
