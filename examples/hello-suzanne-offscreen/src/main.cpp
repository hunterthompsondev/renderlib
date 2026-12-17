#include <renderlib/Renderlib.hpp>

using namespace Renderlib::Object;
using namespace Renderlib::Desc;

int main()
{
    VulkanContext context =
        CreateVulkanContext(VulkanContextCreateInfo::DebugOffscreen("d68545f2-f297-247e-8169-9268e0dccc8f"));

    return 0;
}
