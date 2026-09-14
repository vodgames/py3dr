#include "Sampler.hpp"

#include <algorithm>
#include <utility>

namespace py3d::texture {
namespace {

constexpr float kNoMipmapLodBias = 0.0f;
constexpr float kSmallestLod = 0.0f;
constexpr float kNoAnisotropy = 1.0f;

VkSamplerCreateInfo buildCreateInfo(const SamplerSettings& settings, float maximumAnisotropy)
{
    VkSamplerCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    createInfo.magFilter = VK_FILTER_LINEAR;
    createInfo.minFilter = VK_FILTER_LINEAR;
    createInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
    createInfo.addressModeU = settings.addressMode;
    createInfo.addressModeV = settings.addressMode;
    createInfo.addressModeW = settings.addressMode;
    createInfo.mipLodBias = kNoMipmapLodBias;
    createInfo.minLod = kSmallestLod;
    createInfo.maxLod = static_cast<float>(settings.mipLevelCount);
    createInfo.anisotropyEnable = maximumAnisotropy > kNoAnisotropy ? VK_TRUE : VK_FALSE;
    createInfo.maxAnisotropy = maximumAnisotropy;
    createInfo.borderColor = settings.borderColor;
    createInfo.compareEnable = settings.compareOp != VK_COMPARE_OP_NEVER ? VK_TRUE : VK_FALSE;
    createInfo.compareOp = settings.compareOp;
    return createInfo;
}

float queryDeviceAnisotropyLimit(VkPhysicalDevice physicalDevice)
{
    VkPhysicalDeviceProperties properties{};
    vkGetPhysicalDeviceProperties(physicalDevice, &properties);
    return properties.limits.maxSamplerAnisotropy;
}

}

float selectMaximumAnisotropy(float deviceLimit, float requestedLevel)
{
    if (deviceLimit < kNoAnisotropy || requestedLevel < kNoAnisotropy) {
        return kNoAnisotropy;
    }
    return std::min(deviceLimit, requestedLevel);
}

Sampler::~Sampler()
{
    destroy();
}

Sampler::Sampler(Sampler&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_sampler(std::exchange(other.m_sampler, VK_NULL_HANDLE))
{
}

Sampler& Sampler::operator=(Sampler&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_sampler = std::exchange(other.m_sampler, VK_NULL_HANDLE);
    }
    return *this;
}

void Sampler::destroy()
{
    if (m_device != VK_NULL_HANDLE && m_sampler != VK_NULL_HANDLE) {
        vkDestroySampler(m_device, m_sampler, nullptr);
    }
    m_sampler = VK_NULL_HANDLE;
    m_device = VK_NULL_HANDLE;
}

Sampler Sampler::create(const SamplerSettings& settings)
{
    if (settings.device == VK_NULL_HANDLE || settings.physicalDevice == VK_NULL_HANDLE) {
        return Sampler();
    }

    const float maximumAnisotropy = selectMaximumAnisotropy(
        queryDeviceAnisotropyLimit(settings.physicalDevice), settings.requestedAnisotropyLevel);
    const VkSamplerCreateInfo createInfo = buildCreateInfo(settings, maximumAnisotropy);

    VkSampler samplerHandle = VK_NULL_HANDLE;
    if (vkCreateSampler(settings.device, &createInfo, nullptr, &samplerHandle) != VK_SUCCESS) {
        return Sampler();
    }

    Sampler result;
    result.m_device = settings.device;
    result.m_sampler = samplerHandle;
    return result;
}

bool Sampler::isValid() const
{
    return m_sampler != VK_NULL_HANDLE;
}

VkSampler Sampler::getHandle() const
{
    return m_sampler;
}

}
