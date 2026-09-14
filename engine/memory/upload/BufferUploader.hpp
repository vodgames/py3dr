#pragma once

#include "memory/Buffer.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::memory::upload {

struct BufferUploadSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkQueue transferQueue = VK_NULL_HANDLE;
    VkCommandPool commandPool = VK_NULL_HANDLE;
    std::vector<std::uint32_t> queueFamilyIndices;
};

struct BufferUploadRequest {
    const void* data = nullptr;
    VkDeviceSize sizeBytes = 0;
    VkBufferUsageFlags usage = 0;
};

class BufferUploader {
public:
    explicit BufferUploader(const BufferUploadSettings& settings);

    Buffer createDeviceLocalBuffer(const BufferUploadRequest& request) const;

private:
    Buffer createStagingBuffer(const BufferUploadRequest& request) const;
    bool copyBuffer(VkBuffer source, VkBuffer destination, VkDeviceSize sizeBytes) const;

    BufferUploadSettings m_settings;
};

}
