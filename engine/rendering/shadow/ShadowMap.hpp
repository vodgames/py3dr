#pragma once

#include "memory/Image.hpp"
#include "texture/Sampler.hpp"

#include <vulkan/vulkan.h>

namespace py3d::rendering::shadow {

struct ShadowMapSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkExtent2D extent{};
};

class ShadowMap {
public:
    static ShadowMap create(const ShadowMapSettings& settings);

    ShadowMap() = default;

    ShadowMap(const ShadowMap&) = delete;
    ShadowMap& operator=(const ShadowMap&) = delete;
    ShadowMap(ShadowMap&&) noexcept = default;
    ShadowMap& operator=(ShadowMap&&) noexcept = default;

    bool isValid() const;
    VkImage getImageHandle() const;
    VkImageView getImageViewHandle() const;
    VkSampler getSamplerHandle() const;
    VkFormat getFormat() const;
    VkExtent2D getExtent() const;

private:
    memory::Image m_image;
    texture::Sampler m_sampler;
};

}
