#pragma once

#include "MaterialUniforms.hpp"
#include "memory/Buffer.hpp"

#include <vulkan/vulkan.h>

namespace py3d::material {

struct MaterialSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkDescriptorSet descriptorSet = VK_NULL_HANDLE;
    VkImageView textureImageView = VK_NULL_HANDLE;
    VkSampler textureSampler = VK_NULL_HANDLE;
    MaterialUniforms uniforms;
};

class Material {
public:
    static Material create(const MaterialSettings& settings);

    Material() = default;

    Material(const Material&) = delete;
    Material& operator=(const Material&) = delete;
    Material(Material&&) noexcept = default;
    Material& operator=(Material&&) noexcept = default;

    bool isValid() const;
    VkDescriptorSet getDescriptorSetHandle() const;

private:
    memory::Buffer m_uniformBuffer;
    VkDescriptorSet m_descriptorSet = VK_NULL_HANDLE;
};

}
