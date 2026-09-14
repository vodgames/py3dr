#include "MeshDrawRecorder.hpp"

namespace py3d::rendering::drawing {
namespace {

constexpr std::uint32_t kSingleObjectCount = 1;
constexpr std::uint32_t kFirstBindingIndex = 0;
constexpr std::uint32_t kFirstIndexOffset = 0;
constexpr std::int32_t kFirstVertexOffset = 0;
constexpr std::uint32_t kFirstInstanceIndex = 0;
constexpr std::uint32_t kPushConstantOffset = 0;
constexpr std::uint32_t kSceneDescriptorSetIndex = 0;
constexpr std::uint32_t kMaterialDescriptorSetIndex = 1;
constexpr std::uint32_t kNoDynamicOffsetCount = 0;
constexpr VkDeviceSize kBufferOffset = 0;
constexpr float kMinimumDepth = 0.0f;
constexpr float kMaximumDepth = 1.0f;

VkViewport buildViewport(VkExtent2D imageExtent)
{
    VkViewport viewport{};
    viewport.width = static_cast<float>(imageExtent.width);
    viewport.height = static_cast<float>(imageExtent.height);
    viewport.minDepth = kMinimumDepth;
    viewport.maxDepth = kMaximumDepth;
    return viewport;
}

VkRect2D buildScissor(VkExtent2D imageExtent)
{
    VkRect2D scissor{};
    scissor.extent = imageExtent;
    return scissor;
}

void recordDescriptorSetBinding(VkCommandBuffer commandBuffer,
                                VkPipelineLayout pipelineLayout,
                                std::uint32_t setIndex,
                                VkDescriptorSet descriptorSet)
{
    vkCmdBindDescriptorSets(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelineLayout,
                            setIndex, kSingleObjectCount, &descriptorSet, kNoDynamicOffsetCount,
                            nullptr);
}

void recordMeshBinding(VkCommandBuffer commandBuffer, const MeshDraw& draw)
{
    const VkBuffer vertexBuffer = draw.vertexBuffer;
    vkCmdBindVertexBuffers(commandBuffer, kFirstBindingIndex, kSingleObjectCount, &vertexBuffer,
                           &kBufferOffset);
    vkCmdBindIndexBuffer(commandBuffer, draw.indexBuffer, kBufferOffset, VK_INDEX_TYPE_UINT32);
}

void recordObjectDraw(VkCommandBuffer commandBuffer,
                      VkPipelineLayout pipelineLayout,
                      const MeshDraw& draw)
{
    vkCmdPushConstants(commandBuffer, pipelineLayout, VK_SHADER_STAGE_VERTEX_BIT,
                       kPushConstantOffset,
                       static_cast<std::uint32_t>(sizeof(scene::ObjectTransform)), &draw.transform);
    vkCmdDrawIndexed(commandBuffer, draw.indexCount, kSingleObjectCount, kFirstIndexOffset,
                     kFirstVertexOffset, kFirstInstanceIndex);
}

void recordSceneState(const FrameDrawContext& context, const MeshDrawSettings& settings)
{
    const VkViewport viewport = buildViewport(context.imageExtent);
    const VkRect2D scissor = buildScissor(context.imageExtent);

    vkCmdBindPipeline(context.commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, settings.pipeline);
    vkCmdSetViewport(context.commandBuffer, kFirstBindingIndex, kSingleObjectCount, &viewport);
    vkCmdSetScissor(context.commandBuffer, kFirstBindingIndex, kSingleObjectCount, &scissor);
    if (context.frameIndex < settings.sceneDescriptorSets.size()) {
        recordDescriptorSetBinding(context.commandBuffer, settings.pipelineLayout,
                                   kSceneDescriptorSetIndex,
                                   settings.sceneDescriptorSets[context.frameIndex]);
    }
}

}

MeshDrawRecorder::MeshDrawRecorder(const MeshDrawSettings& settings)
    : m_settings(settings)
{
}

void MeshDrawRecorder::operator()(const FrameDrawContext& context) const
{
    recordSceneState(context, m_settings);

    VkBuffer boundVertexBuffer = VK_NULL_HANDLE;
    VkDescriptorSet boundMaterialDescriptorSet = VK_NULL_HANDLE;
    for (const MeshDraw& draw : m_settings.draws) {
        if (draw.vertexBuffer != boundVertexBuffer) {
            recordMeshBinding(context.commandBuffer, draw);
            boundVertexBuffer = draw.vertexBuffer;
        }
        if (draw.materialDescriptorSet != VK_NULL_HANDLE &&
            draw.materialDescriptorSet != boundMaterialDescriptorSet) {
            recordDescriptorSetBinding(context.commandBuffer, m_settings.pipelineLayout,
                                       kMaterialDescriptorSetIndex, draw.materialDescriptorSet);
            boundMaterialDescriptorSet = draw.materialDescriptorSet;
        }
        recordObjectDraw(context.commandBuffer, m_settings.pipelineLayout, draw);
    }
}

}
