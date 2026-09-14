#pragma once

#include "memory/Image.hpp"

#include <vulkan/vulkan.h>

namespace py3d::rendering::attachment {

struct DepthImageSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkExtent2D extent{};
    VkSampleCountFlagBits sampleCount = VK_SAMPLE_COUNT_1_BIT;
};

VkFormat selectDepthFormat(VkPhysicalDevice physicalDevice, VkFormatFeatureFlags requiredFeatures);

memory::Image createDepthImage(const DepthImageSettings& settings);

}
