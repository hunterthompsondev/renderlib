#include <renderlib/Renderlib.hpp>

using namespace Renderlib::Object;
using namespace Renderlib::Desc;

int main()
{
    VulkanContext context = CreateVulkanContext(VulkanContextCreateInfo::DebugOffscreen(""));

    VulkanCommandPool commandPool = CreateVulkanCommandPool(VulkanCommandPoolCreateInfo::Default(context));
    VulkanCommandBuffer commandBuffer =
        CreateVulkanCommandBuffer(VulkanCommandBufferCreateInfo::Default(context, commandPool));

    uint32_t width = 2048;
    uint32_t height = 2048;
    float widthF = static_cast<float>(width);
    float heightF = static_cast<float>(height);

    // Configure render targets
    VulkanImage renderTarget = CreateVulkanImage(VulkanImageCreateInfo::RenderTarget(context, {width, height}));
    VulkanImageView renderTargetView =
        CreateVulkanImageView(VulkanImageViewCreateInfo::FromImage(context, renderTarget));

    VulkanImage renderTargetDepth =
        CreateVulkanImage(VulkanImageCreateInfo::RenderTargetDepth(context, {width, height}));
    VulkanImageView renderTargetDepthView =
        CreateVulkanImageView(VulkanImageViewCreateInfo::FromImage(context, renderTargetDepth));

    return 0;
}
