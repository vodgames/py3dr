#pragma once

#include "Camera.hpp"
#include "math/Vector3.hpp"

namespace py3d::camera {

struct FlyCameraSettings {
    math::Vector3 positionWorld{};
    float yawRadians = 0.0f;
    float pitchRadians = 0.0f;
    float moveSpeedUnitsPerSecond = 3.0f;
    float lookSensitivityRadiansPerPixel = 0.0025f;
    float verticalFieldOfViewRadians = 1.04719755f;
    float nearPlaneDistance = 0.1f;
    float farPlaneDistance = 100.0f;
};

struct FlyCameraMotion {
    math::Vector3 moveDirectionLocal{};
    float lookDeltaXPixels = 0.0f;
    float lookDeltaYPixels = 0.0f;
    float deltaSeconds = 0.0f;
};

class FlyCamera {
public:
    explicit FlyCamera(const FlyCameraSettings& settings);

    FlyCamera advance(const FlyCameraMotion& motion) const;

    math::Vector3 getPositionWorld() const;
    math::Vector3 computeForwardWorld() const;
    float getPitchRadians() const;
    Camera toCamera(float aspectRatio) const;

private:
    FlyCameraSettings m_settings;
};

}
