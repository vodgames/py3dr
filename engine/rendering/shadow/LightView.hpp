#pragma once

#include "math/Bounds.hpp"
#include "math/Matrix4.hpp"
#include "math/Vector3.hpp"

namespace py3d::rendering::shadow {

struct LightViewSettings {
    math::Vector3 lightPositionWorld{};
    math::Bounds sceneBoundsWorld = math::createEmptyBounds();
};

math::Vector3 selectUpDirectionWorld(math::Vector3 forwardWorld);

float computeCoveringFieldOfViewRadians(float distanceWorld, float radiusWorld);

math::Matrix4 computeLightViewProjection(const LightViewSettings& settings);

}
