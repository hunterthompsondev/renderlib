#pragma once

#include <cstdint>

#include <vector>

#include <renderlib/rhi/resources/ResourceDefs.hpp>

namespace Renderlib::Desc
{

struct QueueCreateInfo
{
    uint32_t familyIndex;
    uint32_t queueIndex;
};

struct QueueSubmitInfo
{
    Resource::QueueHandle queue;
    Resource::FenceHandle fence;
    std::vector<Resource::CommandBufferHandle> commandBuffers;
};

} // namespace Renderlib::Desc
