#include "memory/upload/BufferUploader.hpp"

#include "memory/upload/TransferCommand.hpp"

namespace py3d::memory::upload {
namespace {

constexpr std::uint32_t kSingleObjectCount = 1;
constexpr VkMemoryPropertyFlags kStagingMemoryProperties =
    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

}

BufferUploader::BufferUploader(const BufferUploadSettings& settings)
    : m_settings(settings)
{
}

Buffer BufferUploader::createStagingBuffer(const BufferUploadRequest& request) const
{
    Buffer stagingBuffer = Buffer::create(BufferSettings{
        m_settings.physicalDevice, m_settings.device, request.sizeBytes,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT, kStagingMemoryProperties, {}});
    if (!stagingBuffer.isValid() || !stagingBuffer.writeData(request.data, request.sizeBytes)) {
        return Buffer();
    }
    return stagingBuffer;
}

bool BufferUploader::copyBuffer(VkBuffer source,
                                VkBuffer destination,
                                VkDeviceSize sizeBytes) const
{
    return submitTransferCommand(
        TransferCommandSettings{m_settings.device, m_settings.commandPool,
                                m_settings.transferQueue},
        [source, destination, sizeBytes](VkCommandBuffer commandBuffer) {
            VkBufferCopy region{};
            region.size = sizeBytes;
            vkCmdCopyBuffer(commandBuffer, source, destination, kSingleObjectCount, &region);
        });
}

Buffer BufferUploader::createDeviceLocalBuffer(const BufferUploadRequest& request) const
{
    if (request.data == nullptr || request.sizeBytes == 0) {
        return Buffer();
    }

    const Buffer stagingBuffer = createStagingBuffer(request);
    if (!stagingBuffer.isValid()) {
        return Buffer();
    }

    Buffer deviceBuffer = Buffer::create(BufferSettings{
        m_settings.physicalDevice, m_settings.device, request.sizeBytes,
        request.usage | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, m_settings.queueFamilyIndices});
    if (!deviceBuffer.isValid()) {
        return Buffer();
    }

    if (!copyBuffer(stagingBuffer.getHandle(), deviceBuffer.getHandle(), request.sizeBytes)) {
        return Buffer();
    }
    return deviceBuffer;
}

}
