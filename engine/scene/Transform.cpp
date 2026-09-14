#include "Transform.hpp"

namespace py3d::scene {
namespace {

math::Matrix4 computeRotation(math::Vector3 rotationRadians)
{
    return math::multiply(
        math::createRotationY(rotationRadians.y),
        math::multiply(math::createRotationX(rotationRadians.x),
                       math::createRotationZ(rotationRadians.z)));
}

}

math::Matrix4 computeModelMatrix(const Transform& transform)
{
    return math::multiply(
        math::createTranslation(transform.positionWorld),
        math::multiply(computeRotation(transform.rotationRadians),
                       math::createScale(transform.scaleFactors)));
}

}
