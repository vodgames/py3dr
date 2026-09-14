#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <string>

namespace py3d::rhi::device {

using DeviceScore = std::uint64_t;

struct PhysicalDeviceInfo {
    std::string name;
    VkPhysicalDeviceType type = VK_PHYSICAL_DEVICE_TYPE_OTHER;
    std::uint32_t apiVersion = 0;
    std::uint64_t deviceLocalMemoryBytes = 0;
    std::uint32_t maxImageDimension2D = 0;
    bool hasGraphicsQueue = false;
    bool hasTransferQueue = false;
    bool hasPresentSupport = false;
    bool supportsSwapchainExtension = false;
    bool supportsDynamicRendering = false;
};

bool isPhysicalDeviceSuitable(const PhysicalDeviceInfo& deviceInfo);

DeviceScore scorePhysicalDevice(const PhysicalDeviceInfo& deviceInfo);

}
