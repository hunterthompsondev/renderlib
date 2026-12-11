#pragma once

#include <renderlib/rhi/resources/ResourceDefs.hpp>
#include <renderlib/rhi/types/Types.hpp>

namespace Renderlib::Desc
{

struct BeginRecordingInfo
{
    Resource::CommandBufferHandle commandBuffer;
};

struct EndRecordingInfo
{
    Resource::CommandBufferHandle commandBuffer;
};

} // namespace Renderlib::Desc
