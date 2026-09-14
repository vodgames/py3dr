#pragma once

#include "ShaderBinary.hpp"
#include "VertexLayout.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::pipeline {

struct GraphicsPipelineSettings {
    VkDevice device = VK_NULL_HANDLE;
    VkFormat colorAttachmentFormat = VK_FORMAT_UNDEFINED;
    VkFormat depthAttachmentFormat = VK_FORMAT_UNDEFINED;
    VertexLayout vertexLayout;
    std::vector<VkDescriptorSetLayout> descriptorSetLayouts;
    std::uint32_t pushConstantSizeBytes = 0;
    ShaderBinary vertexShader;
    ShaderBinary fragmentShader;
    VkCullModeFlags cullMode = VK_CULL_MODE_NONE;
    VkSampleCountFlagBits sampleCount = VK_SAMPLE_COUNT_1_BIT;
};

class GraphicsPipeline {
public:
    static GraphicsPipeline create(const GraphicsPipelineSettings& settings);

    GraphicsPipeline() = default;
    ~GraphicsPipeline();

    GraphicsPipeline(const GraphicsPipeline&) = delete;
    GraphicsPipeline& operator=(const GraphicsPipeline&) = delete;
    GraphicsPipeline(GraphicsPipeline&& other) noexcept;
    GraphicsPipeline& operator=(GraphicsPipeline&& other) noexcept;

    bool isValid() const;
    VkPipeline getHandle() const;
    VkPipelineLayout getLayoutHandle() const;

private:
    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    VkPipelineLayout m_pipelineLayout = VK_NULL_HANDLE;
    VkPipeline m_pipeline = VK_NULL_HANDLE;
};

}
