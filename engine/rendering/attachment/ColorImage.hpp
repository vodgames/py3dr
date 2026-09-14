#pragma once

#include "memory/Image.hpp"

#include <vulkan/vulkan.h>

namespace py3d::rendering::attachment {

struct ColorImageSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkExtent2D extent{};
    VkFormat format = VK_FORMAT_UNDEFINED;
    VkSampleCountFlagBits sampleCount = VK_SAMPLE_COUNT_1_BIT;
};

memory::Image createColorImage(const ColorImageSettings& settings);

}
