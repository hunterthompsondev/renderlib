#pragma once

#include <vector>

#include <vulkan/vulkan_raii.hpp>

#include <renderlib/descriptors/VulkanContextDesc.hpp>

namespace Renderlib::Object
{

struct VulkanContextQueueFamily
{
    std::vector<vk::raii::Queue> queues;
    vk::QueueFamilyProperties properties;
};

struct VulkanContext
{
    vk::raii::Context context;
    vk::raii::Instance instance;
    vk::raii::DebugUtilsMessengerEXT debugMessenger;
    vk::raii::PhysicalDevice physicalDevice;
    vk::raii::Device device;
    std::vector<VulkanContextQueueFamily> queueFamilies;
};

VulkanContext CreateVulkanContext(const Desc::VulkanContextCreateInfo &info);

} // namespace Renderlib::Object
