#include <cstdint>

#include <iostream>
#include <memory>
#include <vector>

#include <renderlib/rhi/RHI.hpp>

using namespace Renderlib::Type;
using namespace Renderlib::Object;
using namespace Renderlib::Desc;
using namespace Renderlib::Resource;

int main()
{
    std::unique_ptr<Instance> instance = Instance::Create({.backend = Backend::Vulkan, .debugMode = true});

    AdapterQueryInfo adapter = instance->QueryAdapters()[0]; // Use first adapter for simplicity
    std::unique_ptr<Device> device = instance->CreateDevice({
        .adapter = adapter.handle,
        .queues =
            {
                {.familyIndex = 0, .priorites = {0.5f}}, // Graphics, Compute, Transfer
            },
    });

    QueueFamilyQueryInfo queueFamily = instance->QueryQueueFamilies(adapter.handle)[0];
    QueueHandle queue = device->CreateQueue({.familyIndex = queueFamily.index, .queueIndex = 0});

    CommandPoolHandle commandPool = device->CreateCommandPool({.familyIndex = queueFamily.index, .transient = true});
    CommandBufferHandle commandBuffer = device->CreateCommandBuffer({.pool = commandPool});

    uint32_t outputWidth = 2048;
    uint32_t outputHeight = 2048;
}
