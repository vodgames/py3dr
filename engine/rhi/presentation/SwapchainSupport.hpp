#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <optional>
#include <vector>

namespace py3d::rhi::presentation {

struct SwapchainSupportDetails {
    VkSurfaceCapabilitiesKHR capabilities{};
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;
};

SwapchainSupportDetails querySwapchainSupport(VkPhysicalDevice physicalDevice,
                                             VkSurfaceKHR surface);

std::optional<VkSurfaceFormatKHR> chooseSurfaceFormat(
    const std::vector<VkSurfaceFormatKHR>& availableFormats);

VkPresentModeKHR choosePresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);

VkExtent2D chooseImageExtent(const VkSurfaceCapabilitiesKHR& capabilities,
                             VkExtent2D framebufferExtent);

std::uint32_t chooseImageCount(const VkSurfaceCapabilitiesKHR& capabilities);

}
