#pragma once

#include "Material.hpp"
#include "binding/DescriptorPool.hpp"
#include "binding/DescriptorSetLayout.hpp"

#include <vulkan/vulkan.h>

#include <cstddef>
#include <vector>

namespace py3d::material {

struct MaterialSource {
    MaterialUniforms uniforms;
    VkImageView textureImageView = VK_NULL_HANDLE;
    VkSampler textureSampler = VK_NULL_HANDLE;
};

struct MaterialLibrarySettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    std::vector<MaterialSource> sources;
};

class MaterialLibrary {
public:
    static MaterialLibrary create(const MaterialLibrarySettings& settings);

    MaterialLibrary() = default;

    MaterialLibrary(const MaterialLibrary&) = delete;
    MaterialLibrary& operator=(const MaterialLibrary&) = delete;
    MaterialLibrary(MaterialLibrary&&) noexcept = default;
    MaterialLibrary& operator=(MaterialLibrary&&) noexcept = default;

    bool isValid() const;
    VkDescriptorSetLayout getDescriptorSetLayoutHandle() const;
    VkDescriptorSet getDescriptorSetHandle(std::size_t materialIndex) const;
    std::size_t countMaterials() const;

private:
    binding::DescriptorSetLayout m_descriptorSetLayout;
    binding::DescriptorPool m_descriptorPool;
    std::vector<Material> m_materials;
};

}
