#include "PhysicalDeviceInfo.hpp"

namespace py3d::rhi::device {
namespace {

constexpr DeviceScore kDiscreteDeviceScore = 1000;
constexpr DeviceScore kIntegratedDeviceScore = 250;
constexpr DeviceScore kVirtualDeviceScore = 100;
constexpr DeviceScore kCpuDeviceScore = 10;
constexpr DeviceScore kOtherDeviceScore = 0;
constexpr DeviceScore kDeviceTypeWeight = 1000000000;
constexpr std::uint64_t kBytesPerMebibyte = 1024 * 1024;
constexpr std::uint32_t kImageDimensionWeightDivisor = 1024;

DeviceScore scoreDeviceType(VkPhysicalDeviceType type)
{
    switch (type) {
    case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
        return kDiscreteDeviceScore;
    case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
        return kIntegratedDeviceScore;
    case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
        return kVirtualDeviceScore;
    case VK_PHYSICAL_DEVICE_TYPE_CPU:
        return kCpuDeviceScore;
    default:
        return kOtherDeviceScore;
    }
}

}

bool isPhysicalDeviceSuitable(const PhysicalDeviceInfo& deviceInfo)
{
    return deviceInfo.hasGraphicsQueue && deviceInfo.hasPresentSupport &&
           deviceInfo.supportsSwapchainExtension && deviceInfo.supportsDynamicRendering;
}

DeviceScore scorePhysicalDevice(const PhysicalDeviceInfo& deviceInfo)
{
    if (!isPhysicalDeviceSuitable(deviceInfo)) {
        return 0;
    }

    const DeviceScore typeScore = scoreDeviceType(deviceInfo.type) * kDeviceTypeWeight;
    const DeviceScore memoryScore = deviceInfo.deviceLocalMemoryBytes / kBytesPerMebibyte;
    const DeviceScore dimensionScore =
        deviceInfo.maxImageDimension2D / kImageDimensionWeightDivisor;

    return typeScore + memoryScore + dimensionScore;
}

}
