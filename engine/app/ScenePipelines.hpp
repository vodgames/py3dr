#pragma once

#include "DeviceSetup.hpp"
#include "pipeline/GraphicsPipeline.hpp"
#include "pipeline/ShaderBinary.hpp"
#include "rendering/shadow/ShadowMap.hpp"
#include "rendering/shadow/ShadowPass.hpp"
#include "resource/ResourceLibrary.hpp"
#include "showcase/SceneShading.hpp"

#include <vulkan/vulkan.h>

#include <vector>

namespace py3d::app {

using ShaderLibrary = resource::ResourceLibrary<pipeline::ShaderBinary>;

showcase::SceneShading createSceneShading(const DeviceSelection& selection,
                                          const rendering::shadow::ShadowMap& shadowMap);

pipeline::GraphicsPipeline createMeshPipeline(const DeviceSelection& selection,
                                              ShaderLibrary& shaderLibrary,
                                              const std::vector<VkDescriptorSetLayout>& layouts);

pipeline::GraphicsPipeline createDepthPipeline(const DeviceSelection& selection,
                                               ShaderLibrary& shaderLibrary,
                                               VkFormat depthAttachmentFormat);

rendering::shadow::ShadowPassSettings buildShadowPassSettings(
    const rendering::shadow::ShadowMap& shadowMap,
    const pipeline::GraphicsPipeline& depthPipeline);

}
