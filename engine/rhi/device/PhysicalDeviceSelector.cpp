#include "PhysicalDeviceSelector.hpp"

#include "QueueFamilies.hpp"

#include <string_view>

namespace py3d::rhi::device {
namespace {

constexpr std::uint32_t kMinimumApiVersionForDynamicRendering = VK_API_VERSION_1_3;

std::vector<VkPhysicalDevice> enumeratePhysicalDeviceHandles(VkInstance instance)
{
    std::uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);

    std::vector<VkPhysicalDevice> handles(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, handles.data());
    return handles;
}

std::uint64_t sumDeviceLocalMemoryBytes(VkPhysicalDevice physicalDevice)
{
    VkPhysicalDeviceMemoryProperties memoryProperties{};
    vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memoryProperties);

    std::uint64_t totalBytes = 0;
    for (std::uint32_t heapIndex = 0; heapIndex < memoryProperties.memoryHeapCount; ++heapIndex) {
        const VkMemoryHeap& heap = memoryProperties.memoryHeaps[heapIndex];
        if ((heap.flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) != 0) {
            totalBytes += heap.size;
        }
    }
    return totalBytes;
}

bool supportsSwapchainExtension(VkPhysicalDevice physicalDevice)
{
    std::uint32_t extensionCount = 0;
    vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &extensionCount, nullptr);

    std::vector<VkExtensionProperties> extensions(extensionCount);
    vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &extensionCount,
                                         extensions.data());

    for (const VkExtensionProperties& extension : extensions) {
        if (std::string_view(extension.extensionName) == VK_KHR_SWAPCHAIN_EXTENSION_NAME) {
            return true;
        }
    }
    return false;
}

bool supportsDynamicRendering(VkPhysicalDevice physicalDevice, std::uint32_t apiVersion)
{
    if (apiVersion < kMinimumApiVersionForDynamicRendering) {
        return false;
    }

    VkPhysicalDeviceVulkan13Features vulkan13Features{};
    vulkan13Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;

    VkPhysicalDeviceFeatures2 deviceFeatures{};
    deviceFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    deviceFeatures.pNext = &vulkan13Features;

    vkGetPhysicalDeviceFeatures2(physicalDevice, &deviceFeatures);
    return vulkan13Features.dynamicRendering == VK_TRUE;
}

PhysicalDeviceInfo describePhysicalDevice(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface)
{
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(physicalDevice, &properties);

    const QueueFamilies queueFamilies = findQueueFamilies(physicalDevice, surface);

    PhysicalDeviceInfo info{};
    info.name = properties.deviceName;
    info.type = properties.deviceType;
    info.apiVersion = properties.apiVersion;
    info.deviceLocalMemoryBytes = sumDeviceLocalMemoryBytes(physicalDevice);
    info.maxImageDimension2D = properties.limits.maxImageDimension2D;
    info.hasGraphicsQueue = queueFamilies.graphicsFamily.has_value();
    info.hasTransferQueue = queueFamilies.transferFamily.has_value();
    info.hasPresentSupport = queueFamilies.presentFamily.has_value();
    info.supportsSwapchainExtension = supportsSwapchainExtension(physicalDevice);
    info.supportsDynamicRendering = supportsDynamicRendering(physicalDevice, properties.apiVersion);
    return info;
}

}

std::vector<PhysicalDeviceCandidate> queryPhysicalDevices(VkInstance instance, VkSurfaceKHR surface)
{
    const std::vector<VkPhysicalDevice> handles = enumeratePhysicalDeviceHandles(instance);

    std::vector<PhysicalDeviceCandidate> candidates;
    candidates.reserve(handles.size());
    for (VkPhysicalDevice handle : handles) {
        candidates.push_back(
            PhysicalDeviceCandidate{handle, describePhysicalDevice(handle, surface)});
    }
    return candidates;
}

std::optional<PhysicalDeviceCandidate> selectBestPhysicalDevice(
    const std::vector<PhysicalDeviceCandidate>& candidates,
    const DeviceScoringFunction& scoreDevice)
{
    std::optional<PhysicalDeviceCandidate> bestCandidate;
    DeviceScore bestScore = 0;

    for (const PhysicalDeviceCandidate& candidate : candidates) {
        if (!isPhysicalDeviceSuitable(candidate.info)) {
            continue;
        }
        const DeviceScore score = scoreDevice(candidate.info);
        if (!bestCandidate.has_value() || score > bestScore) {
            bestCandidate = candidate;
            bestScore = score;
        }
    }
    return bestCandidate;
}

}
