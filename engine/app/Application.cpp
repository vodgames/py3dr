#include "Application.hpp"

#include "DeviceSetup.hpp"
#include "ScenePipelines.hpp"
#include "StartupReport.hpp"
#include "platform/Window.hpp"
#include "platform/WindowSystem.hpp"
#include "resource/ResourceLibrary.hpp"
#include "rendering/FrameRenderer.hpp"
#include "rendering/drawing/MeshDrawRecorder.hpp"
#include "rendering/shadow/ShadowMap.hpp"
#include "rhi/CommandPool.hpp"
#include "rhi/DebugMessenger.hpp"
#include "rhi/VulkanInstance.hpp"
#include "rhi/device/RenderDevice.hpp"
#include "rhi/presentation/Surface.hpp"
#include "showcase/SceneLoop.hpp"
#include "showcase/SceneShading.hpp"
#include "showcase/SceneSource.hpp"

#include <cstdlib>
#include <optional>

namespace py3d::app {
namespace {

constexpr std::uint32_t kWindowWidthPixels = 1280;
constexpr std::uint32_t kWindowHeightPixels = 720;
constexpr const char* kWindowTitle = "py3d";
constexpr const char* kSceneFileName = "Default.json";
constexpr VkClearColorValue kClearColor{{0.05f, 0.06f, 0.10f, 1.0f}};
constexpr std::uint32_t kUploadCommandBufferCount = 1;
constexpr VkExtent2D kShadowMapExtent{2048, 2048};

std::vector<std::uint32_t> collectTransferQueueFamilies(const rhi::device::QueueFamilies& families)
{
    const std::uint32_t graphicsFamily = families.graphicsFamily.value();
    const std::uint32_t transferFamily = families.transferFamily.value_or(graphicsFamily);
    if (graphicsFamily == transferFamily) {
        return {graphicsFamily};
    }
    return {graphicsFamily, transferFamily};
}

rhi::CommandPool createUploadCommandPool(const DeviceSelection& selection,
                                         std::uint32_t queueFamilyIndex)
{
    return rhi::CommandPool::create(
        rhi::CommandPoolSettings{selection.device, queueFamilyIndex, kUploadCommandBufferCount});
}

showcase::SceneAssetsSettings buildAssetsSettings(const EngineContext& context,
                                                  const DeviceSelection& selection,
                                                  const std::vector<VkCommandPool>& commandPools)
{
    return showcase::SceneAssetsSettings{selection.physicalDevice,
                                         selection.device,
                                         context.modelDirectory,
                                         context.textureDirectory,
                                         selection.transferQueue,
                                         commandPools.front(),
                                         selection.graphicsQueue,
                                         commandPools.back(),
                                         collectTransferQueueFamilies(selection.queueFamilies)};
}

rendering::FrameRendererSettings buildFrameRendererSettings(const platform::Window& window,
                                                            const EngineContext& context,
                                                            const DeviceSelection& selection)
{
    return rendering::FrameRendererSettings{
        rhi::presentation::SwapchainSettings{selection.physicalDevice, selection.device,
                                             context.surface, selection.queueFamilies,
                                             window.queryFramebufferExtent()},
        selection.graphicsQueue, selection.presentQueue, kClearColor, selection.sampleCount};
}

int runScene(const platform::Window& window,
             const showcase::SceneRuntime& runtime,
             const rendering::FrameRendererSettings& frameRendererSettings)
{
    rendering::FrameRenderer frameRenderer =
        rendering::FrameRenderer::create(frameRendererSettings);
    if (!frameRenderer.isValid()) {
        reportError("Failed to create the frame renderer");
        return EXIT_FAILURE;
    }
    reportSwapchain(frameRenderer.getSwapchain());

    showcase::SceneLoop sceneLoop{window, runtime};
    const int loopResult = sceneLoop.run(frameRenderer);
    if (loopResult != EXIT_SUCCESS) {
        reportError("Frame rendering failed");
    }
    return loopResult;
}

struct RenderingStage {
    const EngineContext& context;
    const DeviceSelection& selection;
    ShaderLibrary& shaderLibrary;
};

int runPipelines(const platform::Window& window,
                 const RenderingStage& stage,
                 showcase::SceneSource& sceneSource)
{
    const rendering::shadow::ShadowMap shadowMap =
        rendering::shadow::ShadowMap::create(rendering::shadow::ShadowMapSettings{
            stage.selection.physicalDevice, stage.selection.device, kShadowMapExtent});
    if (!shadowMap.isValid()) {
        reportError("Failed to create the shadow map");
        return EXIT_FAILURE;
    }

    showcase::SceneShading sceneShading = createSceneShading(stage.selection, shadowMap);
    sceneShading.setSceneLighting(sceneSource.getLighting(),
                                  sceneSource.getScene().getBoundsWorld());
    const pipeline::GraphicsPipeline meshPipeline = createMeshPipeline(
        stage.selection, stage.shaderLibrary,
        {sceneShading.getDescriptorSetLayoutHandle(),
         sceneSource.getAssets().getMaterialDescriptorSetLayoutHandle()});
    const pipeline::GraphicsPipeline depthPipeline =
        createDepthPipeline(stage.selection, stage.shaderLibrary, shadowMap.getFormat());
    if (!sceneShading.isValid() || !meshPipeline.isValid() || !depthPipeline.isValid()) {
        reportError("Failed to create the scene pipelines and their shading resources");
        return EXIT_FAILURE;
    }

    return runScene(window,
                    showcase::SceneRuntime{
                        sceneShading, sceneSource,
                        rendering::drawing::MeshDrawSettings{
                            meshPipeline.getHandle(), meshPipeline.getLayoutHandle(),
                            sceneShading.getDescriptorSetHandles(), {}},
                        buildShadowPassSettings(shadowMap, depthPipeline), reportError},
                    buildFrameRendererSettings(window, stage.context, stage.selection));
}

int runResources(const platform::Window& window,
                 const EngineContext& context,
                 const DeviceSelection& selection)
{
    ShaderLibrary shaderLibrary{context.shaderDirectory, pipeline::readShaderBinary};

    const std::vector<std::uint32_t> transferFamilies =
        collectTransferQueueFamilies(selection.queueFamilies);
    const rhi::CommandPool transferCommandPool =
        createUploadCommandPool(selection, transferFamilies.back());
    const rhi::CommandPool graphicsCommandPool =
        createUploadCommandPool(selection, selection.queueFamilies.graphicsFamily.value());
    const std::filesystem::path scenePath = context.sceneDirectory / kSceneFileName;
    showcase::SceneSource sceneSource = showcase::SceneSource::create(showcase::SceneSourceSettings{
        buildAssetsSettings(context, selection,
                            {transferCommandPool.getHandle(), graphicsCommandPool.getHandle()}),
        scenePath, scene::file::SceneFileLimits{showcase::kSceneMaxLightCount}});
    if (!sceneSource.isValid()) {
        reportError("Invalid scene " + scenePath.string() + ": " + sceneSource.getErrorMessage());
        return EXIT_FAILURE;
    }
    reportScene(sceneSource.getAssets().countMeshes(), sceneSource.countMaterials(),
                sceneSource.countObjects());

    return runPipelines(window, RenderingStage{context, selection, shaderLibrary}, sceneSource);
}

int runDevice(const platform::Window& window, const EngineContext& context)
{
    const std::optional<DeviceSelection> selection = selectDevice(context);
    if (!selection.has_value()) {
        return EXIT_FAILURE;
    }

    const rhi::device::RenderDevice renderDevice =
        rhi::device::RenderDevice::create(selection->physicalDevice, selection->queueFamilies);
    if (!renderDevice.isValid()) {
        reportError("Failed to create the logical device");
        return EXIT_FAILURE;
    }
    return runResources(window, context, withRenderDevice(selection.value(), renderDevice));
}

}

Application::Application(const ApplicationSettings& settings)
    : m_settings(settings)
{
}

int Application::run() const
{
    const platform::WindowSystem windowSystem = platform::WindowSystem::create();
    if (!windowSystem.isValid() || !windowSystem.isVulkanSupported()) {
        reportError("Failed to initialize the window system");
        return EXIT_FAILURE;
    }

    const rhi::VulkanInstance instance =
        rhi::VulkanInstance::create(windowSystem.queryRequiredVulkanExtensions());
    if (!instance.isValid()) {
        reportError("Failed to create the Vulkan instance");
        return EXIT_FAILURE;
    }

    const rhi::DebugMessenger debugMessenger = rhi::DebugMessenger::create(instance.getHandle());
    if (instance.hasValidationLayers() && !debugMessenger.isValid()) {
        reportError("Validation layers enabled but no debug messenger could be installed");
    }

    const platform::Window window = platform::Window::create(
        platform::WindowSettings{kWindowWidthPixels, kWindowHeightPixels, kWindowTitle});
    if (!window.isValid()) {
        reportError("Failed to create the window");
        return EXIT_FAILURE;
    }

    const rhi::presentation::Surface surface = window.createSurface(instance.getHandle());
    if (!surface.isValid()) {
        reportError("Failed to create the presentation surface");
        return EXIT_FAILURE;
    }

    return runDevice(window,
                     EngineContext{instance.getHandle(), surface.getHandle(),
                                   m_settings.shaderDirectory, m_settings.modelDirectory,
                                   m_settings.textureDirectory, m_settings.sceneDirectory});
}

}
