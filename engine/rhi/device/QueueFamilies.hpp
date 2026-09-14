#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <optional>

namespace py3d::rhi::device {

struct QueueFamilies {
    std::optional<std::uint32_t> graphicsFamily;
    std::optional<std::uint32_t> transferFamily;
    std::optional<std::uint32_t> presentFamily;
};

QueueFamilies findQueueFamilies(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface);

}
