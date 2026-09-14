#include "MaterialLibrary.hpp"

#include <utility>

namespace py3d::material {
namespace {

constexpr std::uint32_t kUniformBindingIndex = 0;
constexpr std::uint32_t kTextureBindingIndex = 1;

std::vector<VkDescriptorSetLayoutBinding> describeMaterialBindings()
{
    return {binding::describeFragmentBinding(kUniformBindingIndex,
                                             VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER),
            binding::describeFragmentBinding(kTextureBindingIndex,
                                             VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER)};
}

std::vector<Material> createMaterials(const MaterialLibrarySettings& settings,
                                      const std::vector<VkDescriptorSet>& descriptorSets)
{
    std::vector<Material> materials;
    materials.reserve(settings.sources.size());
    for (std::size_t materialIndex = 0; materialIndex < settings.sources.size(); ++materialIndex) {
        const MaterialSource& source = settings.sources[materialIndex];
        Material material = Material::create(MaterialSettings{
            settings.physicalDevice, settings.device, descriptorSets[materialIndex],
            source.textureImageView, source.textureSampler, source.uniforms});
        if (!material.isValid()) {
            return {};
        }
        materials.push_back(std::move(material));
    }
    return materials;
}

}

MaterialLibrary MaterialLibrary::create(const MaterialLibrarySettings& settings)
{
    if (settings.device == VK_NULL_HANDLE || settings.sources.empty()) {
        return MaterialLibrary();
    }

    const std::vector<VkDescriptorSetLayoutBinding> bindings = describeMaterialBindings();
    const std::uint32_t materialCount = static_cast<std::uint32_t>(settings.sources.size());

    MaterialLibrary result;
    result.m_descriptorSetLayout = binding::DescriptorSetLayout::create(
        binding::DescriptorSetLayoutSettings{settings.device, bindings});
    result.m_descriptorPool = binding::DescriptorPool::create(
        binding::DescriptorPoolSettings{settings.device, bindings, materialCount});
    if (!result.m_descriptorSetLayout.isValid() || !result.m_descriptorPool.isValid()) {
        return MaterialLibrary();
    }

    const std::vector<VkDescriptorSet> descriptorSets =
        result.m_descriptorPool.allocateSets(result.m_descriptorSetLayout.getHandle(),
                                             materialCount);
    if (descriptorSets.size() != settings.sources.size()) {
        return MaterialLibrary();
    }

    result.m_materials = createMaterials(settings, descriptorSets);
    if (result.m_materials.empty()) {
        return MaterialLibrary();
    }
    return result;
}

bool MaterialLibrary::isValid() const
{
    return m_descriptorSetLayout.isValid() && !m_materials.empty();
}

VkDescriptorSetLayout MaterialLibrary::getDescriptorSetLayoutHandle() const
{
    return m_descriptorSetLayout.getHandle();
}

VkDescriptorSet MaterialLibrary::getDescriptorSetHandle(std::size_t materialIndex) const
{
    if (materialIndex >= m_materials.size()) {
        return VK_NULL_HANDLE;
    }
    return m_materials[materialIndex].getDescriptorSetHandle();
}

std::size_t MaterialLibrary::countMaterials() const
{
    return m_materials.size();
}

}
