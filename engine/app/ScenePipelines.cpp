#include "ScenePipelines.hpp"

#include "StartupReport.hpp"
#include "geometry/MeshVertex.hpp"
#include "rendering/FrameRenderer.hpp"
#include "scene/Scene.hpp"

namespace py3d::app {
namespace {

constexpr const char* kVertexShaderFileName = "Mesh.vert.spv";
constexpr const char* kFragmentShaderFileName = "Mesh.frag.spv";
constexpr const char* kDepthVertexShaderFileName = "Depth.vert.spv";

}

showcase::SceneShading createSceneShading(const DeviceSelection& selection,
                                          const rendering::shadow::ShadowMap& shadowMap)
{
    return showcase::SceneShading::create(showcase::SceneShadingSettings{
        selection.physicalDevice, selection.device, rendering::kFramesInFlightCount,
        {selection.queueFamilies.graphicsFamily.value()}, shadowMap.getImageViewHandle(),
        shadowMap.getSamplerHandle()});
}

pipeline::GraphicsPipeline createMeshPipeline(const DeviceSelection& selection,
                                              ShaderLibrary& shaderLibrary,
                                              const std::vector<VkDescriptorSetLayout>& layouts)
{
    const resource::ResourceHandle<pipeline::ShaderBinary> vertexShader =
        shaderLibrary.acquire(kVertexShaderFileName);
    const resource::ResourceHandle<pipeline::ShaderBinary> fragmentShader =
        shaderLibrary.acquire(kFragmentShaderFileName);
    if (vertexShader == nullptr || fragmentShader == nullptr) {
        reportError("Failed to acquire the mesh shaders");
        return pipeline::GraphicsPipeline();
    }

    return pipeline::GraphicsPipeline::create(pipeline::GraphicsPipelineSettings{
        selection.device, selection.colorAttachmentFormat, selection.depthAttachmentFormat,
        geometry::describeMeshVertexLayout(), layouts,
        static_cast<std::uint32_t>(sizeof(scene::ObjectTransform)), *vertexShader, *fragmentShader,
        VK_CULL_MODE_NONE, selection.sampleCount});
}

pipeline::GraphicsPipeline createDepthPipeline(const DeviceSelection& selection,
                                               ShaderLibrary& shaderLibrary,
                                               VkFormat depthAttachmentFormat)
{
    const resource::ResourceHandle<pipeline::ShaderBinary> vertexShader =
        shaderLibrary.acquire(kDepthVertexShaderFileName);
    if (vertexShader == nullptr) {
        reportError("Failed to acquire the depth shader");
        return pipeline::GraphicsPipeline();
    }

    return pipeline::GraphicsPipeline::create(pipeline::GraphicsPipelineSettings{
        selection.device, VK_FORMAT_UNDEFINED, depthAttachmentFormat,
        geometry::describeMeshVertexLayout(), {},
        static_cast<std::uint32_t>(sizeof(scene::ObjectTransform)), *vertexShader, {},
        VK_CULL_MODE_FRONT_BIT});
}

rendering::shadow::ShadowPassSettings buildShadowPassSettings(
    const rendering::shadow::ShadowMap& shadowMap,
    const pipeline::GraphicsPipeline& depthPipeline)
{
    return rendering::shadow::ShadowPassSettings{
        shadowMap.getImageHandle(), shadowMap.getImageViewHandle(), shadowMap.getExtent(),
        rendering::drawing::MeshDrawSettings{depthPipeline.getHandle(),
                                             depthPipeline.getLayoutHandle(), {}, {}}};
}

}
