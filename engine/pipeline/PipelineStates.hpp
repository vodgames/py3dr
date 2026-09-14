#pragma once

#include "VertexLayout.hpp"

#include <vulkan/vulkan.h>

#include <array>
#include <vector>

namespace py3d::pipeline {

struct PipelineStatesSettings {
    VkShaderModule vertexShader = VK_NULL_HANDLE;
    VkShaderModule fragmentShader = VK_NULL_HANDLE;
    VertexLayout vertexLayout;
    VkFormat colorAttachmentFormat = VK_FORMAT_UNDEFINED;
    VkFormat depthAttachmentFormat = VK_FORMAT_UNDEFINED;
    VkCullModeFlags cullMode = VK_CULL_MODE_NONE;
    VkSampleCountFlagBits sampleCount = VK_SAMPLE_COUNT_1_BIT;
};

class PipelineStates {
public:
    explicit PipelineStates(const PipelineStatesSettings& settings);

    PipelineStates(const PipelineStates&) = delete;
    PipelineStates& operator=(const PipelineStates&) = delete;
    PipelineStates(PipelineStates&&) = delete;
    PipelineStates& operator=(PipelineStates&&) = delete;

    VkGraphicsPipelineCreateInfo buildCreateInfo(VkPipelineLayout pipelineLayout) const;

private:
    std::vector<VkPipelineShaderStageCreateInfo> m_shaderStages;
    VkVertexInputBindingDescription m_vertexBinding{};
    std::vector<VkVertexInputAttributeDescription> m_vertexAttributes;
    VkPipelineVertexInputStateCreateInfo m_vertexInput{};
    VkPipelineInputAssemblyStateCreateInfo m_inputAssembly{};
    VkPipelineViewportStateCreateInfo m_viewport{};
    VkPipelineRasterizationStateCreateInfo m_rasterization{};
    VkPipelineMultisampleStateCreateInfo m_multisample{};
    VkPipelineDepthStencilStateCreateInfo m_depthStencil{};
    VkPipelineColorBlendAttachmentState m_blendAttachment{};
    VkPipelineColorBlendStateCreateInfo m_colorBlend{};
    VkPipelineDynamicStateCreateInfo m_dynamicState{};
    VkFormat m_colorAttachmentFormat = VK_FORMAT_UNDEFINED;
    VkPipelineRenderingCreateInfo m_rendering{};
};

}
