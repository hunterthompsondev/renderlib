#pragma once

#include <cstdint>

#include <vector>

#include <renderlib/rhi/resources/ResourceDefs.hpp>

namespace Renderlib::Desc
{

struct FenceCreateInfo
{
    bool startSignaled;
};

struct FenceWaitInfo
{
    std::vector<Resource::FenceHandle> fences;
    bool waitForAll;
    uint64_t timeout;
};

} // namespace Renderlib::Desc
