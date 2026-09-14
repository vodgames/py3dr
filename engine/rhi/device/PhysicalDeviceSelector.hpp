#pragma once

#include "PhysicalDeviceInfo.hpp"

#include <vulkan/vulkan.h>

#include <functional>
#include <optional>
#include <vector>

namespace py3d::rhi::device {

struct PhysicalDeviceCandidate {
    VkPhysicalDevice handle = VK_NULL_HANDLE;
    PhysicalDeviceInfo info;
};

using DeviceScoringFunction = std::function<DeviceScore(const PhysicalDeviceInfo&)>;

std::vector<PhysicalDeviceCandidate> queryPhysicalDevices(VkInstance instance,
                                                          VkSurfaceKHR surface);

std::optional<PhysicalDeviceCandidate> selectBestPhysicalDevice(
    const std::vector<PhysicalDeviceCandidate>& candidates,
    const DeviceScoringFunction& scoreDevice);

}
