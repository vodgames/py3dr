#include "QueueFamilies.hpp"

#include <vector>

namespace py3d::rhi::device {
namespace {

std::vector<VkQueueFamilyProperties> queryQueueFamilyProperties(VkPhysicalDevice physicalDevice)
{
    std::uint32_t familyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &familyCount, nullptr);

    std::vector<VkQueueFamilyProperties> families(familyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &familyCount, families.data());
    return families;
}

bool supportsGraphics(const VkQueueFamilyProperties& family)
{
    return (family.queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0;
}

bool isDedicatedTransfer(const VkQueueFamilyProperties& family)
{
    return (family.queueFlags & VK_QUEUE_TRANSFER_BIT) != 0 && !supportsGraphics(family);
}

bool supportsPresentation(VkPhysicalDevice physicalDevice,
                          std::uint32_t familyIndex,
                          VkSurfaceKHR surface)
{
    VkBool32 isSupported = VK_FALSE;
    vkGetPhysicalDeviceSurfaceSupportKHR(physicalDevice, familyIndex, surface, &isSupported);
    return isSupported == VK_TRUE;
}

}

QueueFamilies findQueueFamilies(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface)
{
    const std::vector<VkQueueFamilyProperties> families =
        queryQueueFamilyProperties(physicalDevice);

    QueueFamilies indices{};
    for (std::uint32_t familyIndex = 0; familyIndex < families.size(); ++familyIndex) {
        const VkQueueFamilyProperties& family = families[familyIndex];
        if (family.queueCount == 0) {
            continue;
        }
        if (!indices.graphicsFamily.has_value() && supportsGraphics(family)) {
            indices.graphicsFamily = familyIndex;
        }
        if (!indices.transferFamily.has_value() && isDedicatedTransfer(family)) {
            indices.transferFamily = familyIndex;
        }
        if (!indices.presentFamily.has_value() &&
            supportsPresentation(physicalDevice, familyIndex, surface)) {
            indices.presentFamily = familyIndex;
        }
    }

    if (!indices.transferFamily.has_value()) {
        indices.transferFamily = indices.graphicsFamily;
    }
    if (indices.graphicsFamily.has_value() && indices.presentFamily.has_value() &&
        supportsPresentation(physicalDevice, indices.graphicsFamily.value(), surface)) {
        indices.presentFamily = indices.graphicsFamily;
    }
    return indices;
}

}
