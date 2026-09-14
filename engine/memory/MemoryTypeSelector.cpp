#include "MemoryTypeSelector.hpp"

namespace py3d::memory {
namespace {

bool isTypeSupported(std::uint32_t supportedTypeBits, std::uint32_t typeIndex)
{
    return (supportedTypeBits & (1u << typeIndex)) != 0;
}

bool hasRequiredProperties(VkMemoryPropertyFlags availableProperties,
                           VkMemoryPropertyFlags requiredProperties)
{
    return (availableProperties & requiredProperties) == requiredProperties;
}

}

std::optional<std::uint32_t> selectMemoryType(
    const VkPhysicalDeviceMemoryProperties& memoryProperties,
    std::uint32_t supportedTypeBits,
    VkMemoryPropertyFlags requiredProperties)
{
    for (std::uint32_t typeIndex = 0; typeIndex < memoryProperties.memoryTypeCount; ++typeIndex) {
        const VkMemoryPropertyFlags availableProperties =
            memoryProperties.memoryTypes[typeIndex].propertyFlags;
        if (isTypeSupported(supportedTypeBits, typeIndex) &&
            hasRequiredProperties(availableProperties, requiredProperties)) {
            return typeIndex;
        }
    }
    return std::nullopt;
}

}
