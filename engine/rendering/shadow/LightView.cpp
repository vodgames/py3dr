#include "LightView.hpp"

#include "camera/Camera.hpp"

#include <algorithm>
#include <cmath>

namespace py3d::rendering::shadow {
namespace {

constexpr float kSquareAspectRatio = 1.0f;
constexpr float kMinimumViewDistance = 0.0001f;
constexpr float kParallelDotProduct = 0.999f;
constexpr float kNarrowestFieldOfViewRadians = 0.2f;
constexpr float kWidestFieldOfViewRadians = 2.8f;
constexpr float kNearPlaneMarginFactor = 0.1f;
constexpr math::Vector3 kVerticalUpWorld{0.0f, 1.0f, 0.0f};
constexpr math::Vector3 kFallbackUpWorld{0.0f, 0.0f, 1.0f};

camera::CameraSettings buildLightCameraSettings(const LightViewSettings& settings,
                                                math::Vector3 targetWorld,
                                                float distanceWorld)
{
    const float radiusWorld = math::computeBoundsRadius(settings.sceneBoundsWorld);
    return camera::CameraSettings{
        settings.lightPositionWorld,
        targetWorld,
        selectUpDirectionWorld(math::subtract(targetWorld, settings.lightPositionWorld)),
        computeCoveringFieldOfViewRadians(distanceWorld, radiusWorld),
        kSquareAspectRatio,
        std::max(distanceWorld - radiusWorld, distanceWorld * kNearPlaneMarginFactor),
        distanceWorld + radiusWorld};
}

}

math::Vector3 selectUpDirectionWorld(math::Vector3 forwardWorld)
{
    if (math::computeLength(forwardWorld) < kMinimumViewDistance) {
        return kVerticalUpWorld;
    }
    const float verticalAlignment =
        std::abs(math::computeDotProduct(math::normalize(forwardWorld), kVerticalUpWorld));
    if (verticalAlignment > kParallelDotProduct) {
        return kFallbackUpWorld;
    }
    return kVerticalUpWorld;
}

float computeCoveringFieldOfViewRadians(float distanceWorld, float radiusWorld)
{
    if (distanceWorld < kMinimumViewDistance) {
        return kWidestFieldOfViewRadians;
    }
    const float halfAngleRadians = std::atan(radiusWorld / distanceWorld);
    return std::clamp(2.0f * halfAngleRadians, kNarrowestFieldOfViewRadians,
                      kWidestFieldOfViewRadians);
}

math::Matrix4 computeLightViewProjection(const LightViewSettings& settings)
{
    if (math::isEmptyBounds(settings.sceneBoundsWorld)) {
        return math::createIdentity();
    }

    const math::Vector3 targetWorld = math::computeBoundsCenter(settings.sceneBoundsWorld);
    const float distanceWorld =
        math::computeLength(math::subtract(targetWorld, settings.lightPositionWorld));
    const float radiusWorld = math::computeBoundsRadius(settings.sceneBoundsWorld);
    if (distanceWorld < kMinimumViewDistance || radiusWorld < kMinimumViewDistance) {
        return math::createIdentity();
    }

    const camera::Camera lightCamera{
        buildLightCameraSettings(settings, targetWorld, distanceWorld)};
    return lightCamera.computeViewProjectionMatrix();
}

}
