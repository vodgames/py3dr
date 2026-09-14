#pragma once

#include "SceneCamera.hpp"
#include "SceneShading.hpp"
#include "SceneSource.hpp"
#include "platform/FrameClock.hpp"
#include "platform/InputReader.hpp"
#include "platform/Window.hpp"
#include "rendering/FrameRenderer.hpp"
#include "rendering/drawing/MeshDrawRecorder.hpp"
#include "rendering/shadow/ShadowPass.hpp"

#include <functional>
#include <string_view>

namespace py3d::app::showcase {

using MessageReporter = std::function<void(std::string_view)>;

struct SceneRuntime {
    SceneShading& shading;
    SceneSource& source;
    rendering::drawing::MeshDrawSettings drawSettings;
    rendering::shadow::ShadowPassSettings shadowSettings;
    MessageReporter reportMessage;
};

class SceneLoop {
public:
    SceneLoop(const platform::Window& window, const SceneRuntime& runtime);

    SceneLoop(const SceneLoop&) = delete;
    SceneLoop& operator=(const SceneLoop&) = delete;

    int run(rendering::FrameRenderer& frameRenderer);

private:
    void advance(float deltaSeconds);
    void reloadSceneIfChanged(float deltaSeconds);
    std::vector<rendering::drawing::MeshDraw> buildDraws(
        const math::Matrix4& viewProjection) const;
    rendering::shadow::ShadowPassSettings buildShadowPass(
        const std::vector<rendering::drawing::MeshDraw>& draws) const;
    bool renderFrame(rendering::FrameRenderer& frameRenderer, VkExtent2D framebufferExtent) const;

    const platform::Window& m_window;
    SceneRuntime m_runtime;
    SceneCamera m_camera;
    platform::InputReader m_inputReader;
    platform::FrameClock m_frameClock;
    float m_secondsSinceReloadCheck = 0.0f;
};

}
