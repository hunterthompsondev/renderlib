#include <renderlib/objects/VulkanContext.hpp>

#include <cctype>
#include <cstdint>

#include <iostream>
#include <string_view>

#include <vulkan/vulkan_raii.hpp>

static bool UuidMatches(const std::array<uint8_t, VK_UUID_SIZE> &uuid, std::string_view str)
{
    constexpr std::string_view hex = "0123456789abcdef";
    size_t nibble = 0;

    for (char c : str)
    {
        if (c == '-')
            continue;
        if (nibble == VK_UUID_SIZE * 2)
            return false; // too long

        const uint8_t byte = uuid[nibble / 2];
        const uint8_t expected = (nibble % 2 == 0) ? (byte >> 4) : (byte & 0x0F);

        if (std::tolower(static_cast<unsigned char>(c)) != hex[expected])
            return false;
        ++nibble;
    }
    return nibble == VK_UUID_SIZE * 2; // reject short strings
}

static VKAPI_ATTR vk::Bool32 VKAPI_CALL DebugCallback(vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
                                                      vk::DebugUtilsMessageTypeFlagsEXT type,
                                                      const vk::DebugUtilsMessengerCallbackDataEXT *pCallbackData,
                                                      void *)
{
    if (severity == vk::DebugUtilsMessageSeverityFlagBitsEXT::eError ||
        severity == vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning)
    {
        std::cerr << "[Vulkan Instance] validation layer: type " << to_string(type)
                  << " msg: " << pCallbackData->pMessage << std::endl;
    }

    return vk::False;
}

namespace Renderlib::Object
{

VulkanContext CreateVulkanContext(const Desc::VulkanContextCreateInfo &info)
{
    vk::ApplicationInfo appInfo = vk::ApplicationInfo{}
                                      .setPApplicationName("renderlib")
                                      .setApplicationVersion(VK_MAKE_VERSION(1, 0, 0))
                                      .setPEngineName("renderlib")
                                      .setEngineVersion(VK_MAKE_VERSION(1, 0, 0))
                                      .setApiVersion(vk::ApiVersion14);

    vk::raii::Context context;

    // Check layer compatibility
    std::vector<vk::LayerProperties> layerProperties = context.enumerateInstanceLayerProperties();

    auto isLayerAvailable = [&layerProperties](const char *layerName) {
        return std::ranges::any_of(layerProperties, [layerName](const auto &available) {
            return strcmp(available.layerName, layerName) == 0;
        });
    };

    auto missingLayerIt = std::ranges::find_if_not(info.layers, isLayerAvailable);

    if (missingLayerIt != info.layers.end())
    {
        throw std::runtime_error(std::string("[Vulkan Context] Required layer not supported: ") + *missingLayerIt);
    }

    // Check extension compatibility
    std::vector<vk::ExtensionProperties> extensionProperties = context.enumerateInstanceExtensionProperties();

    auto isExtensionAvailable = [&extensionProperties](const char *extensionName) {
        return std::ranges::any_of(extensionProperties, [extensionName](const auto &available) {
            return strcmp(available.extensionName, extensionName) == 0;
        });
    };

    auto missingExtensionIt = std::ranges::find_if_not(info.extensions, isExtensionAvailable);

    if (missingExtensionIt != info.extensions.end())
    {
        throw std::runtime_error(std::string("[Vulkan Context] Required extension not supported: ") +
                                 *missingExtensionIt);
    }

    // Create instance
    vk::InstanceCreateInfo createInfo = vk::InstanceCreateInfo{}
                                            .setPApplicationInfo(&appInfo)
                                            .setEnabledLayerCount(static_cast<uint32_t>(info.layers.size()))
                                            .setPpEnabledLayerNames(info.layers.data())
                                            .setEnabledExtensionCount(static_cast<uint32_t>(info.extensions.size()))
                                            .setPpEnabledExtensionNames(info.extensions.data());

    vk::raii::Instance instance(context, createInfo);

    vk::raii::DebugUtilsMessengerEXT debugMessenger = nullptr;
    if (info.debugMessengerEnable)
    {
        vk::DebugUtilsMessageSeverityFlagsEXT severityFlags(vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning |
                                                            vk::DebugUtilsMessageSeverityFlagBitsEXT::eError);
        vk::DebugUtilsMessageTypeFlagsEXT messageTypeFlags(vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral |
                                                           vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance |
                                                           vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation);
        vk::DebugUtilsMessengerCreateInfoEXT debugUtilsMessengerCreateInfoEXT = vk::DebugUtilsMessengerCreateInfoEXT{}
                                                                                    .setMessageSeverity(severityFlags)
                                                                                    .setMessageType(messageTypeFlags)
                                                                                    .setPfnUserCallback(&DebugCallback);

        debugMessenger = instance.createDebugUtilsMessengerEXT(debugUtilsMessengerCreateInfoEXT);
    }

    // Pick physical device
    std::vector<vk::raii::PhysicalDevice> physicalDevices = instance.enumeratePhysicalDevices();
    vk::raii::PhysicalDevice physicalDevice(physicalDevices[0]);
    if (!info.physicalDeviceUUID.empty())
    {
        for (const auto &physicalDeviceCandidate : physicalDevices)
        {
            auto propChain =
                physicalDeviceCandidate.getProperties2<vk::PhysicalDeviceProperties2, vk::PhysicalDeviceIDProperties>();
            const auto &idProps = propChain.get<vk::PhysicalDeviceIDProperties>();
            if (UuidMatches(idProps.deviceUUID, info.physicalDeviceUUID))
            {
                physicalDevice = std::move(physicalDeviceCandidate);
            }
        }
    }

    // Configure device
    std::vector<vk::ExtensionProperties> deviceExtensionProperties =
        physicalDevice.enumerateDeviceExtensionProperties();

    auto isDeviceExtensionAvailable = [&deviceExtensionProperties](const char *extensionName) {
        return std::ranges::any_of(deviceExtensionProperties, [extensionName](const auto &available) {
            return strcmp(available.extensionName, extensionName) == 0;
        });
    };

    auto missingDeviceExtensionIt = std::ranges::find_if_not(info.deviceExtensions, isDeviceExtensionAvailable);

    if (missingDeviceExtensionIt != info.deviceExtensions.end())
    {
        throw std::runtime_error(std::string("[Vulkan Context] Required extension not supported: ") +
                                 *missingDeviceExtensionIt);
    }

    // Configure queues
    std::vector<vk::DeviceQueueCreateInfo> deviceQueueCreateInfos;
    deviceQueueCreateInfos.reserve(info.deviceQueues.size());
    for (const auto &queueFamily : info.deviceQueues)
    {
        vk::DeviceQueueCreateInfo createInfo;
        createInfo.setQueueFamilyIndex(queueFamily.familyIndex).setQueuePriorities(queueFamily.priorities);

        deviceQueueCreateInfos.push_back(createInfo);
    }

    // Feature configuration
    // TODO: Maybe expose later
    vk::PhysicalDeviceFeatures2 f2;
    f2.features.samplerAnisotropy = true;
    f2.features.multiDrawIndirect = true;

    vk::PhysicalDeviceVulkan11Features f11;
    f11.shaderDrawParameters = true;

    vk::PhysicalDeviceVulkan12Features f12;
    f12.timelineSemaphore = true;
    f12.bufferDeviceAddress = true;

    vk::PhysicalDeviceVulkan13Features f13;
    f13.dynamicRendering = true;
    f13.synchronization2 = true;

    vk::StructureChain<vk::PhysicalDeviceFeatures2, vk::PhysicalDeviceVulkan11Features,
                       vk::PhysicalDeviceVulkan12Features, vk::PhysicalDeviceVulkan13Features>
        featureChain{f2, f11, f12, f13};

    vk::DeviceCreateInfo deviceCreateInfo;
    deviceCreateInfo.setPNext(&featureChain.get<vk::PhysicalDeviceFeatures2>())
        .setQueueCreateInfos(deviceQueueCreateInfos)
        .setPEnabledExtensionNames(info.deviceExtensions);

    vk::raii::Device device(physicalDevice, deviceCreateInfo);

    std::vector<VulkanContextQueueFamily> queueFamilies;
    queueFamilies.reserve(info.deviceQueues.size());
    for (const auto &queueFamily : info.deviceQueues)
    {
        std::vector<vk::raii::Queue> queues;
        queues.reserve(queueFamily.priorities.size());
        for (int i = 0; i < queueFamily.priorities.size(); i++)
        {
            queues.emplace_back(device, queueFamily.familyIndex, i);
        }
        queueFamilies.emplace_back(VulkanContextQueueFamily{
            .queues = std::move(queues),
            .properties = physicalDevice.getQueueFamilyProperties()[queueFamily.familyIndex],
        });
    }

    return {
        .context = std::move(context),
        .instance = std::move(instance),
        .debugMessenger = std::move(debugMessenger),
        .physicalDevice = std::move(physicalDevice),
        .device = std::move(device),
        .queueFamilies = std::move(queueFamilies),
    };
}

} // namespace Renderlib::Object
