#pragma once

#include "camera/FlyCamera.hpp"
#include "math/Matrix4.hpp"
#include "platform/InputState.hpp"
#include "scene/SceneDescription.hpp"

#include <vulkan/vulkan.h>

namespace py3d::app::showcase {

class SceneCamera {
public:
    explicit SceneCamera(const scene::CameraDescription& description);

    void advance(const platform::InputState& input, float deltaSeconds);
    math::Vector3 getPositionWorld() const;
    math::Matrix4 computeViewProjection(VkExtent2D framebufferExtent) const;

private:
    camera::FlyCamera m_camera;
};

}
