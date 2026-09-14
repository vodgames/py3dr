#include "PipelineStates.hpp"

namespace py3d::pipeline {
namespace {

constexpr const char* kShaderEntryPointName = "main";
constexpr std::uint32_t kSingleObjectCount = 1;
constexpr std::uint32_t kNoAttachmentCount = 0;
constexpr std::uint32_t kVertexBindingIndex = 0;
constexpr float kLineWidthPixels = 1.0f;
constexpr float kMaximumDepth = 1.0f;
constexpr std::array<VkDynamicState, 2> kDynamicStates{VK_DYNAMIC_STATE_VIEWPORT,
                                                       VK_DYNAMIC_STATE_SCISSOR};

VkPipelineShaderStageCreateInfo buildShaderStage(VkShaderStageFlagBits stage,
                                                 VkShaderModule shaderModule)
{
    VkPipelineShaderStageCreateInfo stageInfo{};
    stageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stageInfo.stage = stage;
    stageInfo.module = shaderModule;
    stageInfo.pName = kShaderEntryPointName;
    return stageInfo;
}

std::vector<VkPipelineShaderStageCreateInfo> buildShaderStages(
    const PipelineStatesSettings& settings)
{
    std::vector<VkPipelineShaderStageCreateInfo> stages{
        buildShaderStage(VK_SHADER_STAGE_VERTEX_BIT, settings.vertexShader)};
    if (settings.fragmentShader != VK_NULL_HANDLE) {
        stages.push_back(buildShaderStage(VK_SHADER_STAGE_FRAGMENT_BIT, settings.fragmentShader));
    }
    return stages;
}

VkVertexInputBindingDescription buildVertexBinding(const VertexLayout& layout)
{
    VkVertexInputBindingDescription binding{};
    binding.binding = kVertexBindingIndex;
    binding.stride = layout.strideBytes;
    binding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    return binding;
}

std::vector<VkVertexInputAttributeDescription> buildVertexAttributes(const VertexLayout& layout)
{
    std::vector<VkVertexInputAttributeDescription> descriptions;
    descriptions.reserve(layout.attributes.size());
    for (const VertexAttribute& attribute : layout.attributes) {
        VkVertexInputAttributeDescription description{};
        description.location = attribute.location;
        description.binding = kVertexBindingIndex;
        description.format = attribute.format;
        description.offset = attribute.offsetBytes;
        descriptions.push_back(description);
    }
    return descriptions;
}

VkPipelineVertexInputStateCreateInfo buildVertexInputState()
{
    VkPipelineVertexInputStateCreateInfo vertexInput{};
    vertexInput.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    return vertexInput;
}

VkPipelineInputAssemblyStateCreateInfo buildInputAssemblyState()
{
    VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
    inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    inputAssembly.primitiveRestartEnable = VK_FALSE;
    return inputAssembly;
}

VkPipelineViewportStateCreateInfo buildViewportState()
{
    VkPipelineViewportStateCreateInfo viewportState{};
    viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportState.viewportCount = kSingleObjectCount;
    viewportState.scissorCount = kSingleObjectCount;
    return viewportState;
}

VkPipelineRasterizationStateCreateInfo buildRasterizationState(VkCullModeFlags cullMode)
{
    VkPipelineRasterizationStateCreateInfo rasterization{};
    rasterization.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterization.polygonMode = VK_POLYGON_MODE_FILL;
    rasterization.cullMode = cullMode;
    rasterization.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rasterization.lineWidth = kLineWidthPixels;
    return rasterization;
}

VkPipelineMultisampleStateCreateInfo buildMultisampleState(VkSampleCountFlagBits sampleCount)
{
    VkPipelineMultisampleStateCreateInfo multisample{};
    multisample.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisample.rasterizationSamples = sampleCount;
    return multisample;
}

VkPipelineDepthStencilStateCreateInfo buildDepthStencilState(VkFormat depthAttachmentFormat)
{
    const bool hasDepthAttachment = depthAttachmentFormat != VK_FORMAT_UNDEFINED;

    VkPipelineDepthStencilStateCreateInfo depthStencil{};
    depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    depthStencil.depthTestEnable = hasDepthAttachment ? VK_TRUE : VK_FALSE;
    depthStencil.depthWriteEnable = hasDepthAttachment ? VK_TRUE : VK_FALSE;
    depthStencil.depthCompareOp = VK_COMPARE_OP_LESS;
    depthStencil.maxDepthBounds = kMaximumDepth;
    return depthStencil;
}

VkPipelineColorBlendAttachmentState buildColorBlendAttachmentState()
{
    VkPipelineColorBlendAttachmentState blendAttachment{};
    blendAttachment.blendEnable = VK_FALSE;
    blendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                                     VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    return blendAttachment;
}

VkPipelineColorBlendStateCreateInfo buildColorBlendState()
{
    VkPipelineColorBlendStateCreateInfo colorBlend{};
    colorBlend.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    return colorBlend;
}

VkPipelineDynamicStateCreateInfo buildDynamicState()
{
    VkPipelineDynamicStateCreateInfo dynamicState{};
    dynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dynamicState.dynamicStateCount = static_cast<std::uint32_t>(kDynamicStates.size());
    dynamicState.pDynamicStates = kDynamicStates.data();
    return dynamicState;
}

VkPipelineRenderingCreateInfo buildRenderingState(VkFormat depthAttachmentFormat)
{
    VkPipelineRenderingCreateInfo rendering{};
    rendering.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
    rendering.depthAttachmentFormat = depthAttachmentFormat;
    return rendering;
}

}

PipelineStates::PipelineStates(const PipelineStatesSettings& settings)
    : m_shaderStages(buildShaderStages(settings))
    , m_vertexBinding(buildVertexBinding(settings.vertexLayout))
    , m_vertexAttributes(buildVertexAttributes(settings.vertexLayout))
    , m_vertexInput(buildVertexInputState())
    , m_inputAssembly(buildInputAssemblyState())
    , m_viewport(buildViewportState())
    , m_rasterization(buildRasterizationState(settings.cullMode))
    , m_multisample(buildMultisampleState(settings.sampleCount))
    , m_depthStencil(buildDepthStencilState(settings.depthAttachmentFormat))
    , m_blendAttachment(buildColorBlendAttachmentState())
    , m_colorBlend(buildColorBlendState())
    , m_dynamicState(buildDynamicState())
    , m_colorAttachmentFormat(settings.colorAttachmentFormat)
    , m_rendering(buildRenderingState(settings.depthAttachmentFormat))
{
    m_vertexInput.vertexBindingDescriptionCount =
        m_vertexBinding.stride > 0 ? kSingleObjectCount : 0;
    m_vertexInput.pVertexBindingDescriptions = &m_vertexBinding;
    m_vertexInput.vertexAttributeDescriptionCount =
        static_cast<std::uint32_t>(m_vertexAttributes.size());
    m_vertexInput.pVertexAttributeDescriptions = m_vertexAttributes.data();

    const bool hasColorAttachment = m_colorAttachmentFormat != VK_FORMAT_UNDEFINED;
    m_colorBlend.attachmentCount = hasColorAttachment ? kSingleObjectCount : kNoAttachmentCount;
    m_colorBlend.pAttachments = &m_blendAttachment;

    m_rendering.colorAttachmentCount =
        hasColorAttachment ? kSingleObjectCount : kNoAttachmentCount;
    m_rendering.pColorAttachmentFormats = &m_colorAttachmentFormat;
}

VkGraphicsPipelineCreateInfo PipelineStates::buildCreateInfo(VkPipelineLayout pipelineLayout) const
{
    VkGraphicsPipelineCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    createInfo.pNext = &m_rendering;
    createInfo.stageCount = static_cast<std::uint32_t>(m_shaderStages.size());
    createInfo.pStages = m_shaderStages.data();
    createInfo.pVertexInputState = &m_vertexInput;
    createInfo.pInputAssemblyState = &m_inputAssembly;
    createInfo.pViewportState = &m_viewport;
    createInfo.pRasterizationState = &m_rasterization;
    createInfo.pMultisampleState = &m_multisample;
    createInfo.pDepthStencilState = &m_depthStencil;
    createInfo.pColorBlendState = &m_colorBlend;
    createInfo.pDynamicState = &m_dynamicState;
    createInfo.layout = pipelineLayout;
    return createInfo;
}

}
