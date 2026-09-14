#include "LightingDescription.hpp"

#include "math/Matrix4.hpp"

namespace py3d::scene {

math::Vector3 computeLightPositionWorld(const LightDescription& light, float elapsedSeconds)
{
    const float orbitAngleRadians = light.orbitSpeedRadiansPerSecond * elapsedSeconds;
    return math::transformPoint(math::createRotationY(orbitAngleRadians), light.positionWorld);
}

}
