#include "ShadowPass.hpp"

namespace py3d::rendering::shadow {
namespace {

constexpr std::uint32_t kSingleObjectCount = 1;
constexpr std::uint32_t kSingleLayerCount = 1;
constexpr std::uint32_t kNoColorAttachment = 0;
constexpr float kClearDepth = 1.0f;
constexpr std::uint32_t kClearStencil = 0;

struct DepthLayoutTransition {
    VkImageLayout oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkImageLayout newLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkAccessFlags sourceAccessMask = 0;
    VkAccessFlags destinationAccessMask = 0;
    VkPipelineStageFlags sourceStage = 0;
    VkPipelineStageFlags destinationStage = 0;
};

constexpr DepthLayoutTransition kTransitionToDepthAttachment{
    VK_IMAGE_LAYOUT_UNDEFINED,
    VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
    VK_ACCESS_SHADER_READ_BIT,
    VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
    VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
    VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT};

constexpr DepthLayoutTransition kTransitionToShaderRead{
    VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
    VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
    VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
    VK_ACCESS_SHADER_READ_BIT,
    VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
    VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT};

void recordDepthLayoutTransition(VkCommandBuffer commandBuffer,
                                 VkImage image,
                                 const DepthLayoutTransition& transition)
{
    VkImageMemoryBarrier barrier{};
    barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.oldLayout = transition.oldLayout;
    barrier.newLayout = transition.newLayout;
    barrier.srcAccessMask = transition.sourceAccessMask;
    barrier.dstAccessMask = transition.destinationAccessMask;
    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.image = image;
    barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
    barrier.subresourceRange.levelCount = kSingleObjectCount;
    barrier.subresourceRange.layerCount = kSingleLayerCount;

    vkCmdPipelineBarrier(commandBuffer, transition.sourceStage, transition.destinationStage, 0, 0,
                         nullptr, 0, nullptr, kSingleObjectCount, &barrier);
}

VkRenderingAttachmentInfo buildDepthAttachment(VkImageView imageView)
{
    VkRenderingAttachmentInfo depthAttachment{};
    depthAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
    depthAttachment.imageView = imageView;
    depthAttachment.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
    depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    depthAttachment.clearValue.depthStencil = VkClearDepthStencilValue{kClearDepth, kClearStencil};
    return depthAttachment;
}

}

std::vector<drawing::MeshDraw> projectDrawsFromLight(const std::vector<drawing::MeshDraw>& draws,
                                                     const math::Matrix4& lightViewProjection)
{
    std::vector<drawing::MeshDraw> projected;
    projected.reserve(draws.size());
    for (const drawing::MeshDraw& draw : draws) {
        projected.push_back(drawing::MeshDraw{
            draw.vertexBuffer, draw.indexBuffer, draw.indexCount, VK_NULL_HANDLE,
            scene::ObjectTransform{math::multiply(lightViewProjection, draw.transform.modelMatrix),
                                   draw.transform.modelMatrix}});
    }
    return projected;
}

ShadowPassRecorder::ShadowPassRecorder(const ShadowPassSettings& settings)
    : m_settings(settings)
{
}

void ShadowPassRecorder::operator()(const drawing::FrameDrawContext& context) const
{
    recordDepthLayoutTransition(context.commandBuffer, m_settings.image,
                                kTransitionToDepthAttachment);

    const VkRenderingAttachmentInfo depthAttachment = buildDepthAttachment(m_settings.imageView);

    VkRenderingInfo renderingInfo{};
    renderingInfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
    renderingInfo.renderArea.offset = VkOffset2D{0, 0};
    renderingInfo.renderArea.extent = m_settings.imageExtent;
    renderingInfo.layerCount = kSingleLayerCount;
    renderingInfo.colorAttachmentCount = kNoColorAttachment;
    renderingInfo.pDepthAttachment = &depthAttachment;

    vkCmdBeginRendering(context.commandBuffer, &renderingInfo);
    const drawing::MeshDrawRecorder recordDraws{m_settings.drawSettings};
    recordDraws(drawing::FrameDrawContext{context.commandBuffer, m_settings.imageExtent,
                                          context.frameIndex});
    vkCmdEndRendering(context.commandBuffer);

    recordDepthLayoutTransition(context.commandBuffer, m_settings.image, kTransitionToShaderRead);
}

}
