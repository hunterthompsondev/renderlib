#include <renderlib/Renderlib.hpp>

using namespace Renderlib::Object;
using namespace Renderlib::Desc;

int main()
{
    VulkanContext context = CreateVulkanContext(VulkanContextCreateInfo::DebugOffscreen(""));

    VulkanCommandPool commandPool = CreateVulkanCommandPool(VulkanCommandPoolCreateInfo::Default(context));
    VulkanCommandBuffer commandBuffer =
        CreateVulkanCommandBuffer(VulkanCommandBufferCreateInfo::Default(context, commandPool));

    return 0;
}
