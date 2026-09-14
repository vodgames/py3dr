#include "Multisampling.hpp"

#include <array>

namespace py3d::rendering::attachment {
namespace {

constexpr std::array<VkSampleCountFlagBits, 4> kSampleCountCandidates{
    VK_SAMPLE_COUNT_8_BIT, VK_SAMPLE_COUNT_4_BIT, VK_SAMPLE_COUNT_2_BIT, VK_SAMPLE_COUNT_1_BIT};

}

VkSampleCountFlagBits selectSampleCount(VkSampleCountFlags supportedCounts,
                                        VkSampleCountFlagBits requestedCount)
{
    for (VkSampleCountFlagBits candidate : kSampleCountCandidates) {
        const bool isWithinRequest = static_cast<VkSampleCountFlags>(candidate) <=
                                     static_cast<VkSampleCountFlags>(requestedCount);
        if (isWithinRequest && (supportedCounts & candidate) != 0) {
            return candidate;
        }
    }
    return VK_SAMPLE_COUNT_1_BIT;
}

VkSampleCountFlags queryColorAndDepthSampleCounts(VkPhysicalDevice physicalDevice)
{
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(physicalDevice, &properties);
    return properties.limits.framebufferColorSampleCounts &
           properties.limits.framebufferDepthSampleCounts;
}

}
