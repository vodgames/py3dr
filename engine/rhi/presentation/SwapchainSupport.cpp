#include "SwapchainSupport.hpp"

#include <algorithm>
#include <limits>

namespace py3d::rhi::presentation {
namespace {

constexpr VkFormat kPreferredImageFormat = VK_FORMAT_B8G8R8A8_SRGB;
constexpr VkColorSpaceKHR kPreferredColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
constexpr VkPresentModeKHR kPreferredPresentMode = VK_PRESENT_MODE_MAILBOX_KHR;
constexpr VkPresentModeKHR kGuaranteedPresentMode = VK_PRESENT_MODE_FIFO_KHR;
constexpr std::uint32_t kImageCountAboveMinimum = 1;
constexpr std::uint32_t kExtentDefinedByWindowManager = std::numeric_limits<std::uint32_t>::max();

std::vector<VkSurfaceFormatKHR> querySurfaceFormats(VkPhysicalDevice physicalDevice,
                                                    VkSurfaceKHR surface)
{
    std::uint32_t formatCount = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount, nullptr);

    std::vector<VkSurfaceFormatKHR> formats(formatCount);
    vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, surface, &formatCount, formats.data());
    return formats;
}

std::vector<VkPresentModeKHR> querySurfacePresentModes(VkPhysicalDevice physicalDevice,
                                                       VkSurfaceKHR surface)
{
    std::uint32_t presentModeCount = 0;
    vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface, &presentModeCount, nullptr);

    std::vector<VkPresentModeKHR> presentModes(presentModeCount);
    vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, surface, &presentModeCount,
                                              presentModes.data());
    return presentModes;
}

bool isPreferredFormat(const VkSurfaceFormatKHR& format)
{
    return format.format == kPreferredImageFormat && format.colorSpace == kPreferredColorSpace;
}

}

SwapchainSupportDetails querySwapchainSupport(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface)
{
    SwapchainSupportDetails details{};
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface, &details.capabilities);
    details.formats = querySurfaceFormats(physicalDevice, surface);
    details.presentModes = querySurfacePresentModes(physicalDevice, surface);
    return details;
}

std::optional<VkSurfaceFormatKHR> chooseSurfaceFormat(
    const std::vector<VkSurfaceFormatKHR>& availableFormats)
{
    if (availableFormats.empty()) {
        return std::nullopt;
    }

    const auto preferredFormat =
        std::find_if(availableFormats.begin(), availableFormats.end(), isPreferredFormat);
    if (preferredFormat != availableFormats.end()) {
        return *preferredFormat;
    }
    return availableFormats.front();
}

VkPresentModeKHR choosePresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes)
{
    const bool hasPreferredMode =
        std::find(availablePresentModes.begin(), availablePresentModes.end(),
                  kPreferredPresentMode) != availablePresentModes.end();
    return hasPreferredMode ? kPreferredPresentMode : kGuaranteedPresentMode;
}

VkExtent2D chooseImageExtent(const VkSurfaceCapabilitiesKHR& capabilities,
                             VkExtent2D framebufferExtent)
{
    if (capabilities.currentExtent.width != kExtentDefinedByWindowManager) {
        return capabilities.currentExtent;
    }

    const VkExtent2D minExtent = capabilities.minImageExtent;
    const VkExtent2D maxExtent = capabilities.maxImageExtent;
    return VkExtent2D{
        std::clamp(framebufferExtent.width, minExtent.width, maxExtent.width),
        std::clamp(framebufferExtent.height, minExtent.height, maxExtent.height)};
}

std::uint32_t chooseImageCount(const VkSurfaceCapabilitiesKHR& capabilities)
{
    const std::uint32_t requestedCount = capabilities.minImageCount + kImageCountAboveMinimum;
    if (capabilities.maxImageCount == 0) {
        return requestedCount;
    }
    return std::min(requestedCount, capabilities.maxImageCount);
}

}
