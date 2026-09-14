#include "ImageUploader.hpp"

#include "memory/Buffer.hpp"
#include "memory/upload/TransferCommand.hpp"

#include <algorithm>

namespace py3d::memory::upload {
namespace {

constexpr std::uint32_t kSingleObjectCount = 1;
constexpr std::uint32_t kFirstMipLevel = 0;
constexpr std::uint32_t kFirstArrayLayer = 0;
constexpr std::uint32_t kSingleDepthLayer = 1;
constexpr std::int32_t kOriginOffset = 0;
constexpr VkMemoryPropertyFlags kStagingMemoryProperties =
    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

struct LevelRange {
    std::uint32_t baseLevel = 0;
    std::uint32_t levelCount = 0;
};

struct LayoutTransition {
    VkImageLayout oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkImageLayout newLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkAccessFlags sourceAccess = 0;
    VkAccessFlags destinationAccess = 0;
    VkPipelineStageFlags sourceStage = 0;
    VkPipelineStageFlags destinationStage = 0;
};

constexpr LayoutTransition kTransitionToTransferDestination{
    VK_IMAGE_LAYOUT_UNDEFINED,
    VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
    0,
    VK_ACCESS_TRANSFER_WRITE_BIT,
    VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
    VK_PIPELINE_STAGE_TRANSFER_BIT};

constexpr LayoutTransition kTransitionToTransferSource{
    VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
    VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
    VK_ACCESS_TRANSFER_WRITE_BIT,
    VK_ACCESS_TRANSFER_READ_BIT,
    VK_PIPELINE_STAGE_TRANSFER_BIT,
    VK_PIPELINE_STAGE_TRANSFER_BIT};

constexpr LayoutTransition kTransitionFromSourceToShaderRead{
    VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
    VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
    VK_ACCESS_TRANSFER_READ_BIT,
    VK_ACCESS_SHADER_READ_BIT,
    VK_PIPELINE_STAGE_TRANSFER_BIT,
    VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT};

constexpr LayoutTransition kTransitionFromDestinationToShaderRead{
    VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
    VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
    VK_ACCESS_TRANSFER_WRITE_BIT,
    VK_ACCESS_SHADER_READ_BIT,
    VK_PIPELINE_STAGE_TRANSFER_BIT,
    VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT};

bool supportsLinearBlit(VkPhysicalDevice physicalDevice, VkFormat format)
{
    VkFormatProperties properties{};
    vkGetPhysicalDeviceFormatProperties(physicalDevice, format, &properties);
    return (properties.optimalTilingFeatures &
            VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT) != 0;
}

void recordLayoutTransition(VkCommandBuffer commandBuffer,
                            VkImage image,
                            const LayoutTransition& transition,
                            LevelRange levels)
{
    if (levels.levelCount == 0) {
        return;
    }

    VkImageMemoryBarrier barrier{};
    barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.oldLayout = transition.oldLayout;
    barrier.newLayout = transition.newLayout;
    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.image = image;
    barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    barrier.subresourceRange.baseMipLevel = levels.baseLevel;
    barrier.subresourceRange.levelCount = levels.levelCount;
    barrier.subresourceRange.layerCount = kSingleObjectCount;
    barrier.srcAccessMask = transition.sourceAccess;
    barrier.dstAccessMask = transition.destinationAccess;

    vkCmdPipelineBarrier(commandBuffer, transition.sourceStage, transition.destinationStage, 0, 0,
                         nullptr, 0, nullptr, kSingleObjectCount, &barrier);
}

void recordBufferToImageCopy(VkCommandBuffer commandBuffer, VkBuffer source, const Image& image)
{
    VkBufferImageCopy region{};
    region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    region.imageSubresource.mipLevel = kFirstMipLevel;
    region.imageSubresource.baseArrayLayer = kFirstArrayLayer;
    region.imageSubresource.layerCount = kSingleObjectCount;
    region.imageExtent =
        VkExtent3D{image.getExtent().width, image.getExtent().height, kSingleDepthLayer};

    vkCmdCopyBufferToImage(commandBuffer, source, image.getHandle(),
                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, kSingleObjectCount, &region);
}

VkImageBlit buildMipBlit(VkExtent2D sourceExtent, VkExtent2D destinationExtent, std::uint32_t level)
{
    VkImageBlit blit{};
    blit.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    blit.srcSubresource.mipLevel = level - kSingleObjectCount;
    blit.srcSubresource.layerCount = kSingleObjectCount;
    blit.srcOffsets[1] = VkOffset3D{static_cast<std::int32_t>(sourceExtent.width),
                                    static_cast<std::int32_t>(sourceExtent.height),
                                    static_cast<std::int32_t>(kSingleDepthLayer)};
    blit.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    blit.dstSubresource.mipLevel = level;
    blit.dstSubresource.layerCount = kSingleObjectCount;
    blit.dstOffsets[1] = VkOffset3D{static_cast<std::int32_t>(destinationExtent.width),
                                    static_cast<std::int32_t>(destinationExtent.height),
                                    static_cast<std::int32_t>(kSingleDepthLayer)};
    blit.srcOffsets[0] = VkOffset3D{kOriginOffset, kOriginOffset, kOriginOffset};
    blit.dstOffsets[0] = VkOffset3D{kOriginOffset, kOriginOffset, kOriginOffset};
    return blit;
}

void recordMipChain(VkCommandBuffer commandBuffer, const Image& image)
{
    VkExtent2D levelExtent = image.getExtent();
    for (std::uint32_t level = 1; level < image.getMipLevelCount(); ++level) {
        recordLayoutTransition(commandBuffer, image.getHandle(), kTransitionToTransferSource,
                               LevelRange{level - kSingleObjectCount, kSingleObjectCount});

        const VkExtent2D nextExtent = computeNextMipExtent(levelExtent);
        const VkImageBlit blit = buildMipBlit(levelExtent, nextExtent, level);
        vkCmdBlitImage(commandBuffer, image.getHandle(), VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                       image.getHandle(), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                       kSingleObjectCount, &blit, VK_FILTER_LINEAR);
        levelExtent = nextExtent;
    }
}

void recordShaderReadTransitions(VkCommandBuffer commandBuffer, const Image& image)
{
    const std::uint32_t lastLevel = image.getMipLevelCount() - kSingleObjectCount;
    recordLayoutTransition(commandBuffer, image.getHandle(), kTransitionFromSourceToShaderRead,
                           LevelRange{kFirstMipLevel, lastLevel});
    recordLayoutTransition(commandBuffer, image.getHandle(),
                           kTransitionFromDestinationToShaderRead,
                           LevelRange{lastLevel, kSingleObjectCount});
}

}

ImageUploader::ImageUploader(const ImageUploadSettings& settings)
    : m_settings(settings)
{
}

VkPhysicalDevice ImageUploader::getPhysicalDevice() const
{
    return m_settings.physicalDevice;
}

VkDevice ImageUploader::getDevice() const
{
    return m_settings.device;
}

bool ImageUploader::copyIntoImage(VkBuffer source, const Image& destination) const
{
    return submitTransferCommand(
        TransferCommandSettings{m_settings.device, m_settings.commandPool, m_settings.queue},
        [source, &destination](VkCommandBuffer commandBuffer) {
            recordLayoutTransition(commandBuffer, destination.getHandle(),
                                   kTransitionToTransferDestination,
                                   LevelRange{kFirstMipLevel, destination.getMipLevelCount()});
            recordBufferToImageCopy(commandBuffer, source, destination);
            recordMipChain(commandBuffer, destination);
            recordShaderReadTransitions(commandBuffer, destination);
        });
}

Image ImageUploader::createSampledImage(const ImageUploadRequest& request) const
{
    if (request.pixels == nullptr || request.sizeBytes == 0) {
        return Image();
    }

    const Buffer stagingBuffer = Buffer::create(BufferSettings{
        m_settings.physicalDevice, m_settings.device, request.sizeBytes,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT, kStagingMemoryProperties, {}});
    if (!stagingBuffer.isValid() || !stagingBuffer.writeData(request.pixels, request.sizeBytes)) {
        return Image();
    }

    const std::uint32_t mipLevelCount =
        supportsLinearBlit(m_settings.physicalDevice, request.format)
            ? computeMipLevelCount(request.extent)
            : kSingleObjectCount;
    Image sampledImage = Image::create(ImageSettings{
        m_settings.physicalDevice, m_settings.device, request.extent, request.format,
        VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
            VK_IMAGE_USAGE_SAMPLED_BIT,
        VK_IMAGE_ASPECT_COLOR_BIT, mipLevelCount});
    if (!sampledImage.isValid() || !copyIntoImage(stagingBuffer.getHandle(), sampledImage)) {
        return Image();
    }
    return sampledImage;
}

}
