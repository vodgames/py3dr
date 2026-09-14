#pragma once

#include "JsonFields.hpp"
#include "scene/SceneDescription.hpp"

namespace py3d::scene::file {

Parsed<CameraDescription> readCameraSection(const nlohmann::json& root);

}
