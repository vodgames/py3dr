#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <optional>

namespace py3d::memory {

std::optional<std::uint32_t> selectMemoryType(
    const VkPhysicalDeviceMemoryProperties& memoryProperties,
    std::uint32_t supportedTypeBits,
    VkMemoryPropertyFlags requiredProperties);

}
