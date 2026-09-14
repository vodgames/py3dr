#pragma once

#include <vulkan/vulkan.h>

namespace py3d::memory {

struct DeviceMemorySettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkMemoryRequirements requirements{};
    VkMemoryPropertyFlags requiredProperties = 0;
};

class DeviceMemory {
public:
    static DeviceMemory allocate(const DeviceMemorySettings& settings);

    DeviceMemory() = default;
    ~DeviceMemory();

    DeviceMemory(const DeviceMemory&) = delete;
    DeviceMemory& operator=(const DeviceMemory&) = delete;
    DeviceMemory(DeviceMemory&& other) noexcept;
    DeviceMemory& operator=(DeviceMemory&& other) noexcept;

    bool isValid() const;
    VkDeviceMemory getHandle() const;

private:
    DeviceMemory(VkDevice device, VkDeviceMemory memory);

    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    VkDeviceMemory m_memory = VK_NULL_HANDLE;
};

}
