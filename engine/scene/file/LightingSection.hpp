#pragma once

#include "JsonFields.hpp"
#include "scene/LightingDescription.hpp"

#include <cstddef>

namespace py3d::scene::file {

Parsed<LightingDescription> readLightingSection(const nlohmann::json& root,
                                                std::size_t maxLightCount);

}
