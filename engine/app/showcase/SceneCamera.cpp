#include "SceneCamera.hpp"

namespace py3d::app::showcase {
namespace {

camera::FlyCameraSettings buildCameraSettings(const scene::CameraDescription& description)
{
    return camera::FlyCameraSettings{description.positionWorld,
                                     description.yawRadians,
                                     description.pitchRadians,
                                     description.moveSpeedUnitsPerSecond,
                                     description.lookSensitivityRadiansPerPixel,
                                     description.verticalFieldOfViewRadians,
                                     description.nearPlaneDistance,
                                     description.farPlaneDistance};
}

float measureAxis(bool isPositivePressed, bool isNegativePressed)
{
    return (isPositivePressed ? 1.0f : 0.0f) - (isNegativePressed ? 1.0f : 0.0f);
}

math::Vector3 computeMoveDirectionLocal(const platform::InputState& input)
{
    return math::Vector3{measureAxis(input.isRightPressed, input.isLeftPressed),
                         measureAxis(input.isUpPressed, input.isDownPressed),
                         measureAxis(input.isForwardPressed, input.isBackwardPressed)};
}

float computeAspectRatio(VkExtent2D framebufferExtent)
{
    return static_cast<float>(framebufferExtent.width) /
           static_cast<float>(framebufferExtent.height);
}

}

SceneCamera::SceneCamera(const scene::CameraDescription& description)
    : m_camera(buildCameraSettings(description))
{
}

void SceneCamera::advance(const platform::InputState& input, float deltaSeconds)
{
    m_camera = m_camera.advance(camera::FlyCameraMotion{computeMoveDirectionLocal(input),
                                                        input.lookDeltaXPixels,
                                                        input.lookDeltaYPixels, deltaSeconds});
}

math::Vector3 SceneCamera::getPositionWorld() const
{
    return m_camera.getPositionWorld();
}

math::Matrix4 SceneCamera::computeViewProjection(VkExtent2D framebufferExtent) const
{
    return m_camera.toCamera(computeAspectRatio(framebufferExtent)).computeViewProjectionMatrix();
}

}
