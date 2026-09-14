#pragma once

#include "DeviceMemory.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::memory {

struct BufferSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkDeviceSize sizeBytes = 0;
    VkBufferUsageFlags usage = 0;
    VkMemoryPropertyFlags memoryProperties = 0;
    std::vector<std::uint32_t> queueFamilyIndices;
};

class Buffer {
public:
    static Buffer create(const BufferSettings& settings);

    Buffer() = default;
    ~Buffer();

    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;
    Buffer(Buffer&& other) noexcept;
    Buffer& operator=(Buffer&& other) noexcept;

    bool isValid() const;
    VkBuffer getHandle() const;
    VkDeviceSize getSizeBytes() const;
    bool writeData(const void* data, VkDeviceSize sizeBytes) const;

private:
    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    VkBuffer m_buffer = VK_NULL_HANDLE;
    DeviceMemory m_memory;
    VkDeviceSize m_sizeBytes = 0;
};

}
