#include "DepthImage.hpp"

#include <array>

namespace py3d::rendering::attachment {
namespace {

constexpr std::uint32_t kSingleMipLevel = 1;
constexpr std::array<VkFormat, 3> kDepthFormatCandidates{
    VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT};

bool supportsFeatures(VkPhysicalDevice physicalDevice,
                      VkFormat format,
                      VkFormatFeatureFlags requiredFeatures)
{
    VkFormatProperties properties{};
    vkGetPhysicalDeviceFormatProperties(physicalDevice, format, &properties);
    return (properties.optimalTilingFeatures & requiredFeatures) == requiredFeatures;
}

}

VkFormat selectDepthFormat(VkPhysicalDevice physicalDevice, VkFormatFeatureFlags requiredFeatures)
{
    for (VkFormat candidate : kDepthFormatCandidates) {
        if (supportsFeatures(physicalDevice, candidate, requiredFeatures)) {
            return candidate;
        }
    }
    return VK_FORMAT_UNDEFINED;
}

memory::Image createDepthImage(const DepthImageSettings& settings)
{
    const VkFormat format =
        selectDepthFormat(settings.physicalDevice, VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT);
    if (format == VK_FORMAT_UNDEFINED) {
        return memory::Image();
    }

    return memory::Image::create(memory::ImageSettings{
        settings.physicalDevice, settings.device, settings.extent, format,
        VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, VK_IMAGE_ASPECT_DEPTH_BIT, kSingleMipLevel,
        settings.sampleCount});
}

}
