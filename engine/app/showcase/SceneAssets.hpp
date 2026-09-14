#pragma once

#include "material/MaterialLibrary.hpp"
#include "memory/upload/MeshBuffers.hpp"
#include "resource/ResourceRegistry.hpp"
#include "scene/SceneDescription.hpp"
#include "texture/Texture.hpp"

#include <vulkan/vulkan.h>

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <vector>

namespace py3d::app::showcase {

struct SceneAssetsSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    std::filesystem::path modelDirectory;
    std::filesystem::path textureDirectory;
    VkQueue transferQueue = VK_NULL_HANDLE;
    VkCommandPool transferCommandPool = VK_NULL_HANDLE;
    VkQueue graphicsQueue = VK_NULL_HANDLE;
    VkCommandPool graphicsCommandPool = VK_NULL_HANDLE;
    std::vector<std::uint32_t> transferQueueFamilyIndices;
};

class SceneAssets {
public:
    static SceneAssets create(const SceneAssetsSettings& settings,
                              const scene::SceneDescription& description);

    SceneAssets() = default;

    SceneAssets(const SceneAssets&) = delete;
    SceneAssets& operator=(const SceneAssets&) = delete;
    SceneAssets(SceneAssets&&) noexcept = default;
    SceneAssets& operator=(SceneAssets&&) noexcept = default;

    bool isValid() const;
    VkDescriptorSetLayout getMaterialDescriptorSetLayoutHandle() const;
    const memory::upload::MeshBuffers* findMesh(std::size_t meshIndex) const;
    VkDescriptorSet getMaterialDescriptorSetHandle(std::size_t materialIndex) const;
    std::size_t countMeshes() const;

private:
    std::vector<resource::ResourceHandle<memory::upload::MeshBuffers>> m_meshes;
    std::vector<resource::ResourceHandle<texture::Texture>> m_textures;
    material::MaterialLibrary m_materials;
};

}
