#include "SceneLoop.hpp"

#include "rendering/FramePresentationPolicy.hpp"

#include <cstdlib>

namespace py3d::app::showcase {
namespace {

constexpr float kReloadCheckIntervalSeconds = 0.5f;

}

SceneLoop::SceneLoop(const platform::Window& window, const SceneRuntime& runtime)
    : m_window(window)
    , m_runtime(runtime)
    , m_camera(runtime.source.getStartupCamera())
    , m_inputReader(window)
{
}

int SceneLoop::run(rendering::FrameRenderer& frameRenderer)
{
    while (!m_window.shouldClose()) {
        platform::Window::pollEvents();

        const VkExtent2D framebufferExtent = m_window.queryFramebufferExtent();
        if (!rendering::isRenderableExtent(framebufferExtent)) {
            platform::Window::waitEvents();
            continue;
        }

        advance(m_frameClock.measureDeltaSeconds());
        if (!renderFrame(frameRenderer, framebufferExtent)) {
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}

void SceneLoop::advance(float deltaSeconds)
{
    reloadSceneIfChanged(deltaSeconds);
    m_camera.advance(m_inputReader.readInputState(), deltaSeconds);
    m_runtime.shading.advance(deltaSeconds);
    m_runtime.source.getScene().advance(deltaSeconds);
}

void SceneLoop::reloadSceneIfChanged(float deltaSeconds)
{
    m_secondsSinceReloadCheck += deltaSeconds;
    if (m_secondsSinceReloadCheck < kReloadCheckIntervalSeconds) {
        return;
    }
    m_secondsSinceReloadCheck = 0.0f;

    const ReloadOutcome outcome = m_runtime.source.reloadIfChanged();
    if (outcome.hasReloaded) {
        m_runtime.shading.setSceneLighting(m_runtime.source.getLighting(),
                                           m_runtime.source.getScene().getBoundsWorld());
    }
    if (!m_runtime.reportMessage) {
        return;
    }
    if (!outcome.errorMessage.empty()) {
        m_runtime.reportMessage("Scene reload refused: " + outcome.errorMessage);
    }
    else if (outcome.hasReloaded) {
        m_runtime.reportMessage("Scene reloaded");
    }
}

std::vector<rendering::drawing::MeshDraw> SceneLoop::buildDraws(
    const math::Matrix4& viewProjection) const
{
    const scene::Scene& sceneObjects = m_runtime.source.getScene();
    const std::vector<std::size_t>& drawOrder = sceneObjects.getDrawOrder();
    const std::vector<scene::ObjectTransform> transforms =
        scene::computeObjectTransforms(sceneObjects, viewProjection, drawOrder);

    std::vector<rendering::drawing::MeshDraw> draws;
    draws.reserve(drawOrder.size());
    for (std::size_t orderIndex = 0; orderIndex < drawOrder.size(); ++orderIndex) {
        const scene::SceneObject& object = sceneObjects.getObjects()[drawOrder[orderIndex]];
        const memory::upload::MeshBuffers* mesh =
            m_runtime.source.getAssets().findMesh(object.meshIndex);
        if (mesh != nullptr) {
            draws.push_back(rendering::drawing::MeshDraw{
                mesh->getVertexBufferHandle(), mesh->getIndexBufferHandle(), mesh->getIndexCount(),
                m_runtime.source.getAssets().getMaterialDescriptorSetHandle(object.materialIndex),
                transforms[orderIndex]});
        }
    }
    return draws;
}

rendering::shadow::ShadowPassSettings SceneLoop::buildShadowPass(
    const std::vector<rendering::drawing::MeshDraw>& draws) const
{
    rendering::shadow::ShadowPassSettings settings = m_runtime.shadowSettings;
    settings.drawSettings.draws = rendering::shadow::projectDrawsFromLight(
        draws, m_runtime.shading.computeShadowViewProjection());
    return settings;
}

bool SceneLoop::renderFrame(rendering::FrameRenderer& frameRenderer,
                            VkExtent2D framebufferExtent) const
{
    const std::vector<rendering::drawing::MeshDraw> draws =
        buildDraws(m_camera.computeViewProjection(framebufferExtent));

    rendering::drawing::MeshDrawSettings frameSettings = m_runtime.drawSettings;
    frameSettings.draws = draws;

    const rendering::drawing::MeshDrawRecorder drawMeshes{frameSettings};
    const rendering::shadow::ShadowPassRecorder drawShadowMap{buildShadowPass(draws)};
    const SceneShading& sceneShading = m_runtime.shading;
    const math::Vector3 cameraPositionWorld = m_camera.getPositionWorld();
    bool hasUploadFailed = false;

    const bool hasRendered = frameRenderer.renderFrame(
        framebufferExtent,
        rendering::drawing::FrameRecorders{
            drawShadowMap,
            [&drawMeshes, &sceneShading, cameraPositionWorld,
             &hasUploadFailed](const rendering::drawing::FrameDrawContext& context) {
                hasUploadFailed =
                    !sceneShading.uploadUniforms(context.frameIndex, cameraPositionWorld);
                if (!hasUploadFailed) {
                    drawMeshes(context);
                }
            }});
    return hasRendered && !hasUploadFailed;
}

}
