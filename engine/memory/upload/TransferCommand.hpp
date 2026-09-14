#pragma once

#include <vulkan/vulkan.h>

#include <functional>

namespace py3d::memory::upload {

struct TransferCommandSettings {
    VkDevice device = VK_NULL_HANDLE;
    VkCommandPool commandPool = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE;
};

using TransferCommandRecorder = std::function<void(VkCommandBuffer)>;

bool submitTransferCommand(const TransferCommandSettings& settings,
                           const TransferCommandRecorder& recordCommands);

}
