#pragma once

#include "math/Matrix4.hpp"
#include "math/Vector3.hpp"

namespace py3d::camera {

struct CameraSettings {
    math::Vector3 positionWorld{};
    math::Vector3 targetWorld{};
    math::Vector3 upWorld{0.0f, 1.0f, 0.0f};
    float verticalFieldOfViewRadians = 0.0f;
    float aspectRatio = 1.0f;
    float nearPlaneDistance = 0.1f;
    float farPlaneDistance = 100.0f;
};

class Camera {
public:
    explicit Camera(const CameraSettings& settings);

    Camera withAspectRatio(float aspectRatio) const;
    Camera withPositionWorld(math::Vector3 positionWorld) const;

    math::Matrix4 computeViewMatrix() const;
    math::Matrix4 computeProjectionMatrix() const;
    math::Matrix4 computeViewProjectionMatrix() const;

private:
    CameraSettings m_settings;
};

}
