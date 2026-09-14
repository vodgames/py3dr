#include "FlyCamera.hpp"

#include <algorithm>
#include <cmath>

namespace py3d::camera {
namespace {

constexpr math::Vector3 kWorldUp{0.0f, 1.0f, 0.0f};
constexpr float kMaximumPitchRadians = 1.55f;
constexpr float kMinimumDisplacementLength = 1e-6f;

float clampPitch(float pitchRadians)
{
    return std::clamp(pitchRadians, -kMaximumPitchRadians, kMaximumPitchRadians);
}

FlyCameraSettings applyLook(const FlyCameraSettings& settings, const FlyCameraMotion& motion)
{
    FlyCameraSettings turned = settings;
    turned.yawRadians =
        settings.yawRadians + motion.lookDeltaXPixels * settings.lookSensitivityRadiansPerPixel;
    turned.pitchRadians = clampPitch(
        settings.pitchRadians - motion.lookDeltaYPixels * settings.lookSensitivityRadiansPerPixel);
    return turned;
}

math::Vector3 computeDisplacement(const FlyCamera& orientedCamera, const FlyCameraMotion& motion)
{
    const math::Vector3 forwardWorld = orientedCamera.computeForwardWorld();
    const math::Vector3 rightWorld =
        math::normalize(math::computeCrossProduct(forwardWorld, kWorldUp));

    math::Vector3 displacement = math::scale(rightWorld, motion.moveDirectionLocal.x);
    displacement = math::add(displacement, math::scale(kWorldUp, motion.moveDirectionLocal.y));
    displacement = math::add(displacement, math::scale(forwardWorld, motion.moveDirectionLocal.z));
    if (math::computeLength(displacement) < kMinimumDisplacementLength) {
        return math::Vector3{};
    }
    return math::normalize(displacement);
}

}

FlyCamera::FlyCamera(const FlyCameraSettings& settings)
    : m_settings(settings)
{
}

FlyCamera FlyCamera::advance(const FlyCameraMotion& motion) const
{
    FlyCameraSettings movedSettings = applyLook(m_settings, motion);

    const FlyCamera orientedCamera{movedSettings};
    const math::Vector3 displacement = computeDisplacement(orientedCamera, motion);
    const float travelledDistance = m_settings.moveSpeedUnitsPerSecond * motion.deltaSeconds;

    movedSettings.positionWorld =
        math::add(m_settings.positionWorld, math::scale(displacement, travelledDistance));
    return FlyCamera{movedSettings};
}

math::Vector3 FlyCamera::getPositionWorld() const
{
    return m_settings.positionWorld;
}

math::Vector3 FlyCamera::computeForwardWorld() const
{
    const float pitchCosine = std::cos(m_settings.pitchRadians);
    return math::Vector3{pitchCosine * std::sin(m_settings.yawRadians),
                         std::sin(m_settings.pitchRadians),
                         -pitchCosine * std::cos(m_settings.yawRadians)};
}

float FlyCamera::getPitchRadians() const
{
    return m_settings.pitchRadians;
}

Camera FlyCamera::toCamera(float aspectRatio) const
{
    CameraSettings settings{};
    settings.positionWorld = m_settings.positionWorld;
    settings.targetWorld = math::add(m_settings.positionWorld, computeForwardWorld());
    settings.upWorld = kWorldUp;
    settings.verticalFieldOfViewRadians = m_settings.verticalFieldOfViewRadians;
    settings.aspectRatio = aspectRatio;
    settings.nearPlaneDistance = m_settings.nearPlaneDistance;
    settings.farPlaneDistance = m_settings.farPlaneDistance;
    return Camera{settings};
}

}
