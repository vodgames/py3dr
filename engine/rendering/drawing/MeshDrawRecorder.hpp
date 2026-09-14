#pragma once

#include "FrameDrawContext.hpp"
#include "scene/Scene.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::rendering::drawing {

struct MeshDraw {
    VkBuffer vertexBuffer = VK_NULL_HANDLE;
    VkBuffer indexBuffer = VK_NULL_HANDLE;
    std::uint32_t indexCount = 0;
    VkDescriptorSet materialDescriptorSet = VK_NULL_HANDLE;
    scene::ObjectTransform transform;
};

struct MeshDrawSettings {
    VkPipeline pipeline = VK_NULL_HANDLE;
    VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
    std::vector<VkDescriptorSet> sceneDescriptorSets;
    std::vector<MeshDraw> draws;
};

class MeshDrawRecorder {
public:
    explicit MeshDrawRecorder(const MeshDrawSettings& settings);

    void operator()(const FrameDrawContext& context) const;

private:
    MeshDrawSettings m_settings;
};

}
