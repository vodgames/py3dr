#pragma once

#include "binding/DescriptorPool.hpp"
#include "binding/DescriptorSetLayout.hpp"
#include "binding/UniformBufferSet.hpp"
#include "math/Bounds.hpp"
#include "math/Matrix4.hpp"
#include "math/Vector3.hpp"
#include "scene/LightingDescription.hpp"

#include <vulkan/vulkan.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace py3d::app::showcase {

constexpr std::size_t kSceneMaxLightCount = PY3D_SCENE_MAX_LIGHT_COUNT;
constexpr std::size_t kStd140AlignmentBytes = 16;
constexpr std::size_t kSceneLightSizeBytes = 32;
constexpr std::size_t kSceneUniformsContentBytes = sizeof(math::Matrix4) + kStd140AlignmentBytes +
                                                   kSceneLightSizeBytes * kSceneMaxLightCount +
                                                   sizeof(std::uint32_t);
constexpr std::size_t kSceneUniformsSizeBytes =
    (kSceneUniformsContentBytes + kStd140AlignmentBytes - 1) / kStd140AlignmentBytes *
    kStd140AlignmentBytes;
constexpr std::size_t kSceneUniformsTailPaddingCount =
    (kSceneUniformsSizeBytes - kSceneUniformsContentBytes) / sizeof(std::uint32_t);

struct SceneLight {
    math::Vector3 positionWorld{};
    float rangeWorld = 0.0f;
    math::Vector3 color{};
    float intensity = 0.0f;
};

// NOTE: std140 rounds a uniform block up to a multiple of sixteen bytes, the tail is explicit here
struct SceneUniforms {
    math::Matrix4 lightViewProjection{};
    math::Vector3 cameraPositionWorld{};
    float ambientFactor = 0.0f;
    std::array<SceneLight, kSceneMaxLightCount> lights{};
    std::uint32_t activeLightCount = 0;
    std::array<std::uint32_t, kSceneUniformsTailPaddingCount> tailPadding{};
};

static_assert(sizeof(SceneLight) == kSceneLightSizeBytes,
              "SceneLight must match the std140 layout of the shader structure");
static_assert(sizeof(SceneUniforms) == kSceneUniformsSizeBytes,
              "SceneUniforms must match the std140 layout of the shader block");

struct SceneShadingState {
    scene::LightingDescription lights;
    math::Bounds sceneBoundsWorld = math::createEmptyBounds();
    float elapsedSeconds = 0.0f;
};

struct SceneShadingSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    std::uint32_t frameCount = 0;
    std::vector<std::uint32_t> queueFamilyIndices;
    VkImageView shadowMapImageView = VK_NULL_HANDLE;
    VkSampler shadowMapSampler = VK_NULL_HANDLE;
};

math::Matrix4 computeShadowViewProjection(const SceneShadingState& state);

SceneUniforms buildSceneUniforms(const SceneShadingState& state,
                                 math::Vector3 cameraPositionWorld);

class SceneShading {
public:
    static SceneShading create(const SceneShadingSettings& settings);

    SceneShading() = default;

    SceneShading(const SceneShading&) = delete;
    SceneShading& operator=(const SceneShading&) = delete;
    SceneShading(SceneShading&&) noexcept = default;
    SceneShading& operator=(SceneShading&&) noexcept = default;

    bool isValid() const;
    VkDescriptorSetLayout getDescriptorSetLayoutHandle() const;
    const std::vector<VkDescriptorSet>& getDescriptorSetHandles() const;

    void setSceneLighting(scene::LightingDescription lights, math::Bounds sceneBoundsWorld);
    void advance(float deltaSeconds);
    math::Matrix4 computeShadowViewProjection() const;
    bool uploadUniforms(std::uint32_t frameIndex, math::Vector3 cameraPositionWorld) const;

private:
    binding::DescriptorSetLayout m_descriptorSetLayout;
    binding::DescriptorPool m_descriptorPool;
    binding::UniformBufferSet m_uniformBuffers;
    SceneShadingState m_state;
};

}
