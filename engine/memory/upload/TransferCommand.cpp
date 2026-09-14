#include "memory/upload/TransferCommand.hpp"

namespace py3d::memory::upload {
namespace {

constexpr std::uint32_t kSingleObjectCount = 1;

VkCommandBuffer allocateCommandBuffer(const TransferCommandSettings& settings)
{
    VkCommandBufferAllocateInfo allocateInfo{};
    allocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocateInfo.commandPool = settings.commandPool;
    allocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocateInfo.commandBufferCount = kSingleObjectCount;

    VkCommandBuffer commandBuffer = VK_NULL_HANDLE;
    if (vkAllocateCommandBuffers(settings.device, &allocateInfo, &commandBuffer) != VK_SUCCESS) {
        return VK_NULL_HANDLE;
    }
    return commandBuffer;
}

bool submitAndWait(VkQueue queue, VkCommandBuffer commandBuffer)
{
    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = kSingleObjectCount;
    submitInfo.pCommandBuffers = &commandBuffer;

    if (vkQueueSubmit(queue, kSingleObjectCount, &submitInfo, VK_NULL_HANDLE) != VK_SUCCESS) {
        return false;
    }
    return vkQueueWaitIdle(queue) == VK_SUCCESS;
}

bool recordAndSubmit(const TransferCommandSettings& settings,
                     VkCommandBuffer commandBuffer,
                     const TransferCommandRecorder& recordCommands)
{
    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
        return false;
    }

    recordCommands(commandBuffer);
    return vkEndCommandBuffer(commandBuffer) == VK_SUCCESS &&
           submitAndWait(settings.queue, commandBuffer);
}

}

bool submitTransferCommand(const TransferCommandSettings& settings,
                           const TransferCommandRecorder& recordCommands)
{
    if (settings.device == VK_NULL_HANDLE || !recordCommands) {
        return false;
    }

    const VkCommandBuffer commandBuffer = allocateCommandBuffer(settings);
    if (commandBuffer == VK_NULL_HANDLE) {
        return false;
    }

    const bool isSubmitted = recordAndSubmit(settings, commandBuffer, recordCommands);
    vkFreeCommandBuffers(settings.device, settings.commandPool, kSingleObjectCount,
                         &commandBuffer);
    return isSubmitted;
}

}
