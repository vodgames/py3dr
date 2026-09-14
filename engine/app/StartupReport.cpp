#include "StartupReport.hpp"

#include <iostream>

namespace py3d::app {
namespace {

constexpr std::uint64_t kBytesPerMebibyte = 1024 * 1024;

std::string_view describeDeviceType(VkPhysicalDeviceType type)
{
    switch (type) {
    case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
        return "discrete";
    case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
        return "integrated";
    case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
        return "virtual";
    case VK_PHYSICAL_DEVICE_TYPE_CPU:
        return "cpu";
    default:
        return "other";
    }
}

std::string_view describeUnsuitability(const rhi::device::PhysicalDeviceInfo& deviceInfo)
{
    if (!deviceInfo.hasGraphicsQueue) {
        return " (no graphics queue)";
    }
    if (!deviceInfo.hasPresentSupport) {
        return " (no presentation support)";
    }
    if (!deviceInfo.supportsSwapchainExtension) {
        return " (no swapchain extension)";
    }
    if (!deviceInfo.supportsDynamicRendering) {
        return " (no dynamic rendering)";
    }
    return "";
}

void reportPhysicalDevice(const rhi::device::PhysicalDeviceInfo& deviceInfo)
{
    std::cout << "  - " << deviceInfo.name << " [" << describeDeviceType(deviceInfo.type) << "]"
              << " memory " << deviceInfo.deviceLocalMemoryBytes / kBytesPerMebibyte << " MiB"
              << " score " << rhi::device::scorePhysicalDevice(deviceInfo)
              << describeUnsuitability(deviceInfo) << '\n';
}

}

void reportPhysicalDevices(const std::vector<rhi::device::PhysicalDeviceCandidate>& candidates)
{
    std::cout << "Vulkan physical devices (" << candidates.size() << "):\n";
    for (const rhi::device::PhysicalDeviceCandidate& candidate : candidates) {
        reportPhysicalDevice(candidate.info);
    }
}

void reportSelectedDevice(const rhi::device::PhysicalDeviceInfo& deviceInfo)
{
    std::cout << "Selected device: " << deviceInfo.name << '\n';
}

void reportScene(std::size_t meshCount, std::size_t materialCount, std::size_t objectCount)
{
    std::cout << "Scene loaded: " << meshCount << " meshes, " << materialCount << " materials, "
              << objectCount << " objects" << '\n';
}

void reportSwapchain(const rhi::presentation::Swapchain& swapchain)
{
    const VkExtent2D extent = swapchain.getImageExtent();
    std::cout << "Swapchain created: " << swapchain.getImageCount() << " images, " << extent.width
              << "x" << extent.height << '\n';
}

void reportError(std::string_view message)
{
    std::cerr << message << '\n';
}

}
