#pragma once

#include <cstdint>

#include <vector>

#include <renderlib/rhi/resources/ResourceDefs.hpp>

namespace Renderlib::Desc
{

struct FenceCreateInfo
{
    bool startSignaled = false;
};

struct FenceWaitInfo
{
    std::vector<Resource::FenceHandle> fences;
    bool waitForAll = true;
    uint64_t timeout = UINT64_MAX;
};

} // namespace Renderlib::Desc
