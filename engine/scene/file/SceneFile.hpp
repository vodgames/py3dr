#pragma once

#include "scene/SceneDescription.hpp"

#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

namespace py3d::scene::file {

struct SceneFileLimits {
    std::size_t maxLightCount = 0;
};

struct SceneFileResult {
    std::optional<SceneDescription> description;
    std::string errorMessage;
};

SceneFileResult parseSceneDescription(std::string_view text, const SceneFileLimits& limits);

SceneFileResult readSceneFile(const std::filesystem::path& path, const SceneFileLimits& limits);

}
