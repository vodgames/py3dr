#pragma once

#include "math/Vector3.hpp"

#include <vector>

namespace py3d::scene {

struct LightDescription {
    math::Vector3 positionWorld{};
    math::Vector3 color{1.0f, 1.0f, 1.0f};
    float rangeWorld = 0.0f;
    float intensity = 0.0f;
    float orbitSpeedRadiansPerSecond = 0.0f;
};

struct LightingDescription {
    float ambientFactor = 0.12f;
    std::vector<LightDescription> lights;
};

math::Vector3 computeLightPositionWorld(const LightDescription& light, float elapsedSeconds);

}
