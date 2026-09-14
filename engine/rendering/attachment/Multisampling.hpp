#pragma once

#include <vulkan/vulkan.h>

namespace py3d::rendering::attachment {

VkSampleCountFlagBits selectSampleCount(VkSampleCountFlags supportedCounts,
                                        VkSampleCountFlagBits requestedCount);

VkSampleCountFlags queryColorAndDepthSampleCounts(VkPhysicalDevice physicalDevice);

}
