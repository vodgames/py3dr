#include "RenderTarget.hpp"

namespace py3d::rendering::attachment {
namespace {

constexpr std::uint32_t kSingleObjectCount = 1;
constexpr std::uint32_t kSingleLayerCount = 1;
constexpr float kClearDepth = 1.0f;
constexpr std::uint32_t kClearStencil = 0;

struct ImageLayoutTransition {
    VkImageLayout oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkImageLayout newLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkAccessFlags sourceAccessMask = 0;
    VkAccessFlags destinationAccessMask = 0;
    VkPipelineStageFlags sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
    VkPipelineStageFlags destinationStage = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
    VkImageAspectFlags aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
};

constexpr ImageLayoutTransition kTransitionToColorAttachment{
    VK_IMAGE_LAYOUT_UNDEFINED,
    VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
    0,
    VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
    VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
    VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
    VK_IMAGE_ASPECT_COLOR_BIT};

constexpr ImageLayoutTransition kTransitionToPresentSource{
    VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
    VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
    VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
    0,
    VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
    VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
    VK_IMAGE_ASPECT_COLOR_BIT};

constexpr ImageLayoutTransition kTransitionToDepthAttachment{
    VK_IMAGE_LAYOUT_UNDEFINED,
    VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
    0,
    VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
    VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
    VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
    VK_IMAGE_ASPECT_DEPTH_BIT};

void recordImageLayoutTransition(VkCommandBuffer commandBuffer,
                                 VkImage image,
                                 const ImageLayoutTransition& transition)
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
    barrier.subresourceRange.aspectMask = transition.aspectMask;
    barrier.subresourceRange.levelCount = kSingleObjectCount;
    barrier.subresourceRange.layerCount = kSingleLayerCount;

    vkCmdPipelineBarrier(commandBuffer, transition.sourceStage, transition.destinationStage, 0, 0,
                         nullptr, 0, nullptr, kSingleObjectCount, &barrier);
}

bool isMultisampled(const RenderTarget& target)
{
    return target.multisampledColorImageView != VK_NULL_HANDLE;
}

VkRenderingAttachmentInfo buildColorAttachment(const RenderTarget& target)
{
    VkRenderingAttachmentInfo colorAttachment{};
    colorAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
    colorAttachment.imageView =
        isMultisampled(target) ? target.multisampledColorImageView : target.colorImageView;
    colorAttachment.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    if (isMultisampled(target)) {
        colorAttachment.resolveMode = VK_RESOLVE_MODE_AVERAGE_BIT;
        colorAttachment.resolveImageView = target.colorImageView;
        colorAttachment.resolveImageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    }
    colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    colorAttachment.clearValue.color = target.clearColor;
    return colorAttachment;
}

VkRenderingAttachmentInfo buildDepthAttachment(const RenderTarget& target)
{
    VkRenderingAttachmentInfo depthAttachment{};
    depthAttachment.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
    depthAttachment.imageView = target.depthImageView;
    depthAttachment.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
    depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    depthAttachment.clearValue.depthStencil = VkClearDepthStencilValue{kClearDepth, kClearStencil};
    return depthAttachment;
}

}

void recordFrameCommands(const drawing::FrameDrawContext& context,
                         const RenderTarget& target,
                         const drawing::FrameRecorders& recorders)
{
    const VkCommandBuffer commandBuffer = context.commandBuffer;

    if (recorders.recordOffscreenCommands) {
        recorders.recordOffscreenCommands(context);
    }

    recordImageLayoutTransition(commandBuffer, target.colorImage, kTransitionToColorAttachment);
    if (isMultisampled(target)) {
        recordImageLayoutTransition(commandBuffer, target.multisampledColorImage,
                                    kTransitionToColorAttachment);
    }
    recordImageLayoutTransition(commandBuffer, target.depthImage, kTransitionToDepthAttachment);

    const VkRenderingAttachmentInfo colorAttachment = buildColorAttachment(target);
    const VkRenderingAttachmentInfo depthAttachment = buildDepthAttachment(target);

    VkRenderingInfo renderingInfo{};
    renderingInfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
    renderingInfo.renderArea.offset = VkOffset2D{0, 0};
    renderingInfo.renderArea.extent = target.imageExtent;
    renderingInfo.layerCount = kSingleLayerCount;
    renderingInfo.colorAttachmentCount = kSingleObjectCount;
    renderingInfo.pColorAttachments = &colorAttachment;
    renderingInfo.pDepthAttachment = &depthAttachment;

    vkCmdBeginRendering(commandBuffer, &renderingInfo);
    if (recorders.recordDrawCommands) {
        recorders.recordDrawCommands(context);
    }
    vkCmdEndRendering(commandBuffer);

    recordImageLayoutTransition(commandBuffer, target.colorImage, kTransitionToPresentSource);
}

}
