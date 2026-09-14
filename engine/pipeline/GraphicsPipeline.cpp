#include "GraphicsPipeline.hpp"

#include "PipelineStates.hpp"
#include "ShaderModule.hpp"

#include <utility>

namespace py3d::pipeline {
namespace {

constexpr std::uint32_t kSingleObjectCount = 1;
constexpr std::uint32_t kPushConstantOffset = 0;
constexpr std::uint32_t kEmptyObjectCount = 0;

VkPipelineLayout createPipelineLayout(const GraphicsPipelineSettings& settings)
{
    VkPushConstantRange pushConstantRange{};
    pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
    pushConstantRange.offset = kPushConstantOffset;
    pushConstantRange.size = settings.pushConstantSizeBytes;

    VkPipelineLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layoutInfo.setLayoutCount = static_cast<std::uint32_t>(settings.descriptorSetLayouts.size());
    layoutInfo.pSetLayouts = settings.descriptorSetLayouts.data();
    layoutInfo.pushConstantRangeCount =
        settings.pushConstantSizeBytes > 0 ? kSingleObjectCount : kEmptyObjectCount;
    layoutInfo.pPushConstantRanges = &pushConstantRange;

    VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
    if (vkCreatePipelineLayout(settings.device, &layoutInfo, nullptr, &pipelineLayout) !=
        VK_SUCCESS) {
        return VK_NULL_HANDLE;
    }
    return pipelineLayout;
}

PipelineStatesSettings buildStatesSettings(const GraphicsPipelineSettings& settings,
                                           const ShaderModule& vertexShader,
                                           const ShaderModule& fragmentShader)
{
    return PipelineStatesSettings{vertexShader.getHandle(),
                                  fragmentShader.getHandle(),
                                  settings.vertexLayout,
                                  settings.colorAttachmentFormat,
                                  settings.depthAttachmentFormat,
                                  settings.cullMode,
                                  settings.sampleCount};
}

}

GraphicsPipeline::~GraphicsPipeline()
{
    destroy();
}

GraphicsPipeline::GraphicsPipeline(GraphicsPipeline&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_pipelineLayout(std::exchange(other.m_pipelineLayout, VK_NULL_HANDLE))
    , m_pipeline(std::exchange(other.m_pipeline, VK_NULL_HANDLE))
{
}

GraphicsPipeline& GraphicsPipeline::operator=(GraphicsPipeline&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_pipelineLayout = std::exchange(other.m_pipelineLayout, VK_NULL_HANDLE);
        m_pipeline = std::exchange(other.m_pipeline, VK_NULL_HANDLE);
    }
    return *this;
}

void GraphicsPipeline::destroy()
{
    if (m_device != VK_NULL_HANDLE) {
        if (m_pipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(m_device, m_pipeline, nullptr);
        }
        if (m_pipelineLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(m_device, m_pipelineLayout, nullptr);
        }
    }
    m_pipeline = VK_NULL_HANDLE;
    m_pipelineLayout = VK_NULL_HANDLE;
    m_device = VK_NULL_HANDLE;
}

GraphicsPipeline GraphicsPipeline::create(const GraphicsPipelineSettings& settings)
{
    const bool hasFragmentShader = !settings.fragmentShader.words.empty();
    const ShaderModule vertexShader = ShaderModule::create(settings.device, settings.vertexShader);
    const ShaderModule fragmentShader =
        hasFragmentShader ? ShaderModule::create(settings.device, settings.fragmentShader)
                          : ShaderModule();
    if (!vertexShader.isValid() || (hasFragmentShader && !fragmentShader.isValid())) {
        return GraphicsPipeline();
    }

    GraphicsPipeline result;
    result.m_device = settings.device;
    result.m_pipelineLayout = createPipelineLayout(settings);
    if (result.m_pipelineLayout == VK_NULL_HANDLE) {
        return GraphicsPipeline();
    }

    const PipelineStates states{buildStatesSettings(settings, vertexShader, fragmentShader)};
    const VkGraphicsPipelineCreateInfo createInfo = states.buildCreateInfo(result.m_pipelineLayout);
    if (vkCreateGraphicsPipelines(settings.device, VK_NULL_HANDLE, kSingleObjectCount, &createInfo,
                                  nullptr, &result.m_pipeline) != VK_SUCCESS) {
        return GraphicsPipeline();
    }
    return result;
}

bool GraphicsPipeline::isValid() const
{
    return m_pipeline != VK_NULL_HANDLE;
}

VkPipeline GraphicsPipeline::getHandle() const
{
    return m_pipeline;
}

VkPipelineLayout GraphicsPipeline::getLayoutHandle() const
{
    return m_pipelineLayout;
}

}
