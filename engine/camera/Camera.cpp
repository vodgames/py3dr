#include "Camera.hpp"

namespace py3d::camera {

Camera::Camera(const CameraSettings& settings)
    : m_settings(settings)
{
}

Camera Camera::withAspectRatio(float aspectRatio) const
{
    CameraSettings settings = m_settings;
    settings.aspectRatio = aspectRatio;
    return Camera(settings);
}

Camera Camera::withPositionWorld(math::Vector3 positionWorld) const
{
    CameraSettings settings = m_settings;
    settings.positionWorld = positionWorld;
    return Camera(settings);
}

math::Matrix4 Camera::computeViewMatrix() const
{
    return math::createLookAtView(m_settings.positionWorld, m_settings.targetWorld,
                                  m_settings.upWorld);
}

math::Matrix4 Camera::computeProjectionMatrix() const
{
    return math::createPerspectiveProjection(math::PerspectiveProjectionSettings{
        m_settings.verticalFieldOfViewRadians, m_settings.aspectRatio,
        m_settings.nearPlaneDistance, m_settings.farPlaneDistance});
}

math::Matrix4 Camera::computeViewProjectionMatrix() const
{
    return math::multiply(computeProjectionMatrix(), computeViewMatrix());
}

}
