#pragma once

#include "SceneAssets.hpp"
#include "scene/Scene.hpp"
#include "scene/file/SceneFile.hpp"

#include <vulkan/vulkan.h>

#include <filesystem>
#include <string>

namespace py3d::app::showcase {

struct SceneSourceSettings {
    SceneAssetsSettings assetsSettings;
    std::filesystem::path scenePath;
    scene::file::SceneFileLimits limits;
};

struct ReloadOutcome {
    bool hasReloaded = false;
    std::string errorMessage;
};

class SceneSource {
public:
    static SceneSource create(const SceneSourceSettings& settings);

    SceneSource() = default;

    SceneSource(const SceneSource&) = delete;
    SceneSource& operator=(const SceneSource&) = delete;
    SceneSource(SceneSource&&) noexcept = default;
    SceneSource& operator=(SceneSource&&) noexcept = default;

    bool isValid() const;
    ReloadOutcome reloadIfChanged();

    const std::string& getErrorMessage() const;
    const SceneAssets& getAssets() const;
    scene::Scene& getScene();
    const scene::CameraDescription& getStartupCamera() const;
    const scene::LightingDescription& getLighting() const;
    std::size_t countMaterials() const;
    std::size_t countObjects() const;

private:
    SceneSourceSettings m_settings;
    SceneAssets m_assets;
    std::string m_errorMessage;
    scene::Scene m_scene{{}, {}};
    scene::CameraDescription m_startupCamera;
    scene::LightingDescription m_lighting;
    std::size_t m_materialCount = 0;
    std::filesystem::file_time_type m_lastWriteTime;
};

}
