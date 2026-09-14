#include "ShadowMap.hpp"

#include "rendering/attachment/DepthImage.hpp"

namespace py3d::rendering::shadow {
namespace {

constexpr VkFormatFeatureFlags kRequiredFormatFeatures =
    VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT;
constexpr VkImageUsageFlags kShadowMapUsage =
    VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
constexpr std::uint32_t kSingleMipLevel = 1;
constexpr float kNoAnisotropy = 1.0f;

texture::SamplerSettings describeComparisonSampler(const ShadowMapSettings& settings)
{
    return texture::SamplerSettings{settings.physicalDevice,
                                    settings.device,
                                    kSingleMipLevel,
                                    VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER,
                                    VK_COMPARE_OP_LESS_OR_EQUAL,
                                    VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE,
                                    kNoAnisotropy};
}

}

ShadowMap ShadowMap::create(const ShadowMapSettings& settings)
{
    const VkFormat format =
        attachment::selectDepthFormat(settings.physicalDevice, kRequiredFormatFeatures);
    if (format == VK_FORMAT_UNDEFINED) {
        return ShadowMap();
    }

    ShadowMap result;
    result.m_image = memory::Image::create(
        memory::ImageSettings{settings.physicalDevice, settings.device, settings.extent, format,
                              kShadowMapUsage, VK_IMAGE_ASPECT_DEPTH_BIT});
    result.m_sampler = texture::Sampler::create(describeComparisonSampler(settings));
    if (!result.m_image.isValid() || !result.m_sampler.isValid()) {
        return ShadowMap();
    }
    return result;
}

bool ShadowMap::isValid() const
{
    return m_image.isValid() && m_sampler.isValid();
}

VkImage ShadowMap::getImageHandle() const
{
    return m_image.getHandle();
}

VkImageView ShadowMap::getImageViewHandle() const
{
    return m_image.getImageView();
}

VkSampler ShadowMap::getSamplerHandle() const
{
    return m_sampler.getHandle();
}

VkFormat ShadowMap::getFormat() const
{
    return m_image.getFormat();
}

VkExtent2D ShadowMap::getExtent() const
{
    return m_image.getExtent();
}

}
