#include "SceneShading.hpp"

#include "binding/DescriptorWrites.hpp"
#include "rendering/shadow/LightView.hpp"

#include <algorithm>
#include <utility>

namespace py3d::app::showcase {
namespace {

constexpr std::uint32_t kSceneUniformBindingIndex = 0;
constexpr std::uint32_t kShadowMapBindingIndex = 1;
constexpr std::size_t kShadowCastingLightIndex = 0;

std::vector<VkDescriptorSetLayoutBinding> describeSceneBindings()
{
    return {binding::describeFragmentBinding(kSceneUniformBindingIndex,
                                             VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER),
            binding::describeFragmentBinding(kShadowMapBindingIndex,
                                             VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER)};
}

SceneLight buildLight(const scene::LightDescription& light, float elapsedSeconds)
{
    return SceneLight{scene::computeLightPositionWorld(light, elapsedSeconds), light.rangeWorld,
                      light.color, light.intensity};
}

bool bindShadowMapToDescriptorSets(const SceneShadingSettings& settings,
                                   const std::vector<VkDescriptorSet>& descriptorSets)
{
    for (VkDescriptorSet descriptorSet : descriptorSets) {
        const binding::TextureBinding shadowMapBinding{settings.device, kShadowMapBindingIndex,
                                                       settings.shadowMapImageView,
                                                       settings.shadowMapSampler, descriptorSet};
        if (!binding::writeTextureDescriptor(shadowMapBinding)) {
            return false;
        }
    }
    return true;
}

}

math::Matrix4 computeShadowViewProjection(const SceneShadingState& state)
{
    if (state.lights.lights.size() <= kShadowCastingLightIndex) {
        return math::createIdentity();
    }

    const scene::LightDescription& caster = state.lights.lights[kShadowCastingLightIndex];
    return rendering::shadow::computeLightViewProjection(rendering::shadow::LightViewSettings{
        scene::computeLightPositionWorld(caster, state.elapsedSeconds), state.sceneBoundsWorld});
}

SceneUniforms buildSceneUniforms(const SceneShadingState& state,
                                 math::Vector3 cameraPositionWorld)
{
    const std::size_t lightCount = std::min(state.lights.lights.size(), kSceneMaxLightCount);

    SceneUniforms uniforms{};
    uniforms.lightViewProjection = computeShadowViewProjection(state);
    uniforms.cameraPositionWorld = cameraPositionWorld;
    uniforms.ambientFactor = state.lights.ambientFactor;
    uniforms.activeLightCount = static_cast<std::uint32_t>(lightCount);
    for (std::size_t lightIndex = 0; lightIndex < lightCount; ++lightIndex) {
        uniforms.lights[lightIndex] =
            buildLight(state.lights.lights[lightIndex], state.elapsedSeconds);
    }
    return uniforms;
}

SceneShading SceneShading::create(const SceneShadingSettings& settings)
{
    if (settings.device == VK_NULL_HANDLE || settings.frameCount == 0) {
        return SceneShading();
    }

    const std::vector<VkDescriptorSetLayoutBinding> bindings = describeSceneBindings();

    SceneShading result;
    result.m_descriptorSetLayout =
        binding::DescriptorSetLayout::create(binding::DescriptorSetLayoutSettings{settings.device,
                                                                                 bindings});
    result.m_descriptorPool = binding::DescriptorPool::create(
        binding::DescriptorPoolSettings{settings.device, bindings, settings.frameCount});
    if (!result.m_descriptorSetLayout.isValid() || !result.m_descriptorPool.isValid()) {
        return SceneShading();
    }

    const std::vector<VkDescriptorSet> descriptorSets = result.m_descriptorPool.allocateSets(
        result.m_descriptorSetLayout.getHandle(), settings.frameCount);
    result.m_uniformBuffers = binding::UniformBufferSet::create(binding::UniformBufferSetSettings{
        settings.physicalDevice, settings.device, sizeof(SceneUniforms), kSceneUniformBindingIndex,
        descriptorSets, settings.queueFamilyIndices});
    if (!result.m_uniformBuffers.isValid() ||
        !bindShadowMapToDescriptorSets(settings, descriptorSets)) {
        return SceneShading();
    }

    return result;
}

bool SceneShading::isValid() const
{
    return m_descriptorSetLayout.isValid() && m_uniformBuffers.isValid();
}

VkDescriptorSetLayout SceneShading::getDescriptorSetLayoutHandle() const
{
    return m_descriptorSetLayout.getHandle();
}

const std::vector<VkDescriptorSet>& SceneShading::getDescriptorSetHandles() const
{
    return m_uniformBuffers.getDescriptorSetHandles();
}

void SceneShading::setSceneLighting(scene::LightingDescription lights,
                                    math::Bounds sceneBoundsWorld)
{
    m_state.lights = std::move(lights);
    m_state.sceneBoundsWorld = sceneBoundsWorld;
}

void SceneShading::advance(float deltaSeconds)
{
    m_state.elapsedSeconds += deltaSeconds;
}

math::Matrix4 SceneShading::computeShadowViewProjection() const
{
    return showcase::computeShadowViewProjection(m_state);
}

bool SceneShading::uploadUniforms(std::uint32_t frameIndex,
                                  math::Vector3 cameraPositionWorld) const
{
    return m_uniformBuffers.update(frameIndex, buildSceneUniforms(m_state, cameraPositionWorld));
}

}
