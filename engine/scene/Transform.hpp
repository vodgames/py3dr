#pragma once

#include "math/Matrix4.hpp"
#include "math/Vector3.hpp"

namespace py3d::scene {

struct Transform {
    math::Vector3 positionWorld{};
    math::Vector3 rotationRadians{};
    math::Vector3 scaleFactors{1.0f, 1.0f, 1.0f};
};

math::Matrix4 computeModelMatrix(const Transform& transform);

}
