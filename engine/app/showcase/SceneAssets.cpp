#include "SceneAssets.hpp"

#include "geometry/ObjParser.hpp"
#include "memory/upload/BufferUploader.hpp"
#include "memory/upload/ImageUploader.hpp"
#include "resource/ResourceLibrary.hpp"
#include "texture/ImageFile.hpp"

#include <utility>

namespace py3d::app::showcase {
namespace {

using MeshRegistry = resource::ResourceRegistry<memory::upload::MeshBuffers>;
using TextureRegistry = resource::ResourceRegistry<texture::Texture>;

MeshRegistry::ResourceLoader makeMeshLoader(const SceneAssetsSettings& settings)
{
    return [settings](std::string_view fileName) -> std::optional<memory::upload::MeshBuffers> {
        const std::optional<geometry::MeshData> mesh =
            geometry::readObjModel(settings.modelDirectory / fileName);
        if (!mesh.has_value()) {
            return std::nullopt;
        }

        memory::upload::MeshBuffers buffers = memory::upload::MeshBuffers::create(
            memory::upload::BufferUploader{memory::upload::BufferUploadSettings{
                settings.physicalDevice, settings.device, settings.transferQueue,
                settings.transferCommandPool, settings.transferQueueFamilyIndices}},
            mesh.value());
        if (!buffers.isValid()) {
            return std::nullopt;
        }
        return buffers;
    };
}

TextureRegistry::ResourceLoader makeTextureLoader(const SceneAssetsSettings& settings)
{
    return [settings](std::string_view fileName) -> std::optional<texture::Texture> {
        const std::optional<texture::TextureData> textureData =
            texture::readImageFile(settings.textureDirectory / fileName);
        if (!textureData.has_value()) {
            return std::nullopt;
        }

        texture::Texture uploadedTexture = texture::Texture::create(
            memory::upload::ImageUploader{memory::upload::ImageUploadSettings{
                settings.physicalDevice, settings.device, settings.graphicsQueue,
                settings.graphicsCommandPool}},
            textureData.value());
        if (!uploadedTexture.isValid()) {
            return std::nullopt;
        }
        return uploadedTexture;
    };
}

std::vector<material::MaterialSource> buildMaterialSources(
    const std::vector<scene::MaterialDescription>& descriptions,
    const std::vector<resource::ResourceHandle<texture::Texture>>& textures)
{
    std::vector<material::MaterialSource> sources;
    sources.reserve(descriptions.size());
    for (std::size_t materialIndex = 0; materialIndex < descriptions.size(); ++materialIndex) {
        const scene::MaterialDescription& description = descriptions[materialIndex];
        const texture::Texture& materialTexture = *textures[materialIndex];
        sources.push_back(material::MaterialSource{
            material::MaterialUniforms{description.surfaceColor, description.specularPower},
            materialTexture.getImageView(), materialTexture.getSamplerHandle()});
    }
    return sources;
}

}

SceneAssets SceneAssets::create(const SceneAssetsSettings& settings,
                                const scene::SceneDescription& description)
{
    MeshRegistry meshRegistry{makeMeshLoader(settings)};
    TextureRegistry textureRegistry{makeTextureLoader(settings)};

    SceneAssets result;
    for (const std::string& meshFileName : description.meshFileNames) {
        result.m_meshes.push_back(meshRegistry.acquire(meshFileName));
        if (result.m_meshes.back() == nullptr) {
            return SceneAssets();
        }
    }
    for (const scene::MaterialDescription& materialDescription : description.materials) {
        result.m_textures.push_back(textureRegistry.acquire(materialDescription.textureFileName));
        if (result.m_textures.back() == nullptr) {
            return SceneAssets();
        }
    }

    result.m_materials = material::MaterialLibrary::create(material::MaterialLibrarySettings{
        settings.physicalDevice, settings.device,
        buildMaterialSources(description.materials, result.m_textures)});
    if (!result.m_materials.isValid()) {
        return SceneAssets();
    }
    return result;
}

bool SceneAssets::isValid() const
{
    return !m_meshes.empty() && m_materials.isValid();
}

VkDescriptorSetLayout SceneAssets::getMaterialDescriptorSetLayoutHandle() const
{
    return m_materials.getDescriptorSetLayoutHandle();
}

const memory::upload::MeshBuffers* SceneAssets::findMesh(std::size_t meshIndex) const
{
    if (meshIndex >= m_meshes.size()) {
        return nullptr;
    }
    return m_meshes[meshIndex].get();
}

VkDescriptorSet SceneAssets::getMaterialDescriptorSetHandle(std::size_t materialIndex) const
{
    return m_materials.getDescriptorSetHandle(materialIndex);
}

std::size_t SceneAssets::countMeshes() const
{
    return m_meshes.size();
}

}
