#pragma once

#include "rhi/device/QueueFamilies.hpp"
#include "rhi/device/RenderDevice.hpp"

#include <vulkan/vulkan.h>

#include <filesystem>
#include <optional>

namespace py3d::app {

struct EngineContext {
    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    std::filesystem::path shaderDirectory;
    std::filesystem::path modelDirectory;
    std::filesystem::path textureDirectory;
    std::filesystem::path sceneDirectory;
};

struct DeviceSelection {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    rhi::device::QueueFamilies queueFamilies;
    VkFormat colorAttachmentFormat = VK_FORMAT_UNDEFINED;
    VkFormat depthAttachmentFormat = VK_FORMAT_UNDEFINED;
    VkSampleCountFlagBits sampleCount = VK_SAMPLE_COUNT_1_BIT;
    VkQueue graphicsQueue = VK_NULL_HANDLE;
    VkQueue transferQueue = VK_NULL_HANDLE;
    VkQueue presentQueue = VK_NULL_HANDLE;
};

std::optional<DeviceSelection> selectDevice(const EngineContext& context);

DeviceSelection withRenderDevice(const DeviceSelection& selection,
                                 const rhi::device::RenderDevice& renderDevice);

}
