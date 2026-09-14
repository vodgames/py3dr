#pragma once

#include "Transform.hpp"

#include <cstddef>

namespace py3d::scene {

struct SceneObject {
    Transform transform;
    float spinSpeedRadiansPerSecond = 0.0f;
    std::size_t meshIndex = 0;
    std::size_t materialIndex = 0;
};

}
