#include "SceneSource.hpp"

#include <system_error>
#include <utility>

namespace py3d::app::showcase {
namespace {

std::vector<math::Bounds> collectMeshBounds(const SceneAssets& assets)
{
    std::vector<math::Bounds> meshBounds;
    meshBounds.reserve(assets.countMeshes());
    for (std::size_t meshIndex = 0; meshIndex < assets.countMeshes(); ++meshIndex) {
        const memory::upload::MeshBuffers* mesh = assets.findMesh(meshIndex);
        meshBounds.push_back(mesh != nullptr ? mesh->getBoundsModel()
                                             : math::createEmptyBounds());
    }
    return meshBounds;
}

std::filesystem::file_time_type readWriteTime(const std::filesystem::path& path)
{
    std::error_code failure;
    const std::filesystem::file_time_type writeTime =
        std::filesystem::last_write_time(path, failure);
    if (failure) {
        return std::filesystem::file_time_type{};
    }
    return writeTime;
}

}

SceneSource SceneSource::create(const SceneSourceSettings& settings)
{
    SceneSource result;
    const scene::file::SceneFileResult loaded =
        scene::file::readSceneFile(settings.scenePath, settings.limits);
    if (!loaded.description.has_value()) {
        result.m_errorMessage = loaded.errorMessage;
        return result;
    }

    result.m_settings = settings;
    result.m_assets = SceneAssets::create(settings.assetsSettings, loaded.description.value());
    if (!result.m_assets.isValid()) {
        result.m_errorMessage = "the scene assets could not be uploaded";
        return result;
    }

    result.m_scene = scene::Scene{loaded.description->objects, collectMeshBounds(result.m_assets)};
    result.m_startupCamera = loaded.description->camera;
    result.m_lighting = loaded.description->lighting;
    result.m_materialCount = loaded.description->materials.size();
    result.m_lastWriteTime = readWriteTime(settings.scenePath);
    return result;
}

bool SceneSource::isValid() const
{
    return m_assets.isValid();
}

ReloadOutcome SceneSource::reloadIfChanged()
{
    const std::filesystem::file_time_type writeTime = readWriteTime(m_settings.scenePath);
    if (writeTime == m_lastWriteTime) {
        return ReloadOutcome{};
    }
    m_lastWriteTime = writeTime;

    const scene::file::SceneFileResult loaded =
        scene::file::readSceneFile(m_settings.scenePath, m_settings.limits);
    if (!loaded.description.has_value()) {
        return ReloadOutcome{false, loaded.errorMessage};
    }

    if (vkDeviceWaitIdle(m_settings.assetsSettings.device) != VK_SUCCESS) {
        return ReloadOutcome{false, "the device did not become idle before reloading the scene"};
    }

    SceneAssets reloadedAssets =
        SceneAssets::create(m_settings.assetsSettings, loaded.description.value());
    if (!reloadedAssets.isValid()) {
        return ReloadOutcome{false, "the reloaded scene assets could not be uploaded"};
    }

    m_assets = std::move(reloadedAssets);
    m_scene = scene::Scene{loaded.description->objects, collectMeshBounds(m_assets)};
    m_lighting = loaded.description->lighting;
    m_materialCount = loaded.description->materials.size();
    return ReloadOutcome{true, {}};
}

const std::string& SceneSource::getErrorMessage() const
{
    return m_errorMessage;
}

const SceneAssets& SceneSource::getAssets() const
{
    return m_assets;
}

scene::Scene& SceneSource::getScene()
{
    return m_scene;
}

const scene::CameraDescription& SceneSource::getStartupCamera() const
{
    return m_startupCamera;
}

const scene::LightingDescription& SceneSource::getLighting() const
{
    return m_lighting;
}

std::size_t SceneSource::countMaterials() const
{
    return m_materialCount;
}

std::size_t SceneSource::countObjects() const
{
    return m_scene.getObjects().size();
}

}
