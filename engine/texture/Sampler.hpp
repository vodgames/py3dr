#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>

namespace py3d::texture {

struct SamplerSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    std::uint32_t mipLevelCount = 1;
    VkSamplerAddressMode addressMode = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    VkCompareOp compareOp = VK_COMPARE_OP_NEVER;
    VkBorderColor borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
    float requestedAnisotropyLevel = 8.0f;
};

float selectMaximumAnisotropy(float deviceLimit, float requestedLevel);

class Sampler {
public:
    static Sampler create(const SamplerSettings& settings);

    Sampler() = default;
    ~Sampler();

    Sampler(const Sampler&) = delete;
    Sampler& operator=(const Sampler&) = delete;
    Sampler(Sampler&& other) noexcept;
    Sampler& operator=(Sampler&& other) noexcept;

    bool isValid() const;
    VkSampler getHandle() const;

private:
    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    VkSampler m_sampler = VK_NULL_HANDLE;
};

}
