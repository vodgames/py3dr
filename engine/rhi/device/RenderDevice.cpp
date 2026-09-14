#include "RenderDevice.hpp"

#include <array>
#include <set>
#include <utility>
#include <vector>

namespace py3d::rhi::device {
namespace {

constexpr float kDefaultQueuePriority = 1.0f;
constexpr std::array<const char*, 1> kRequiredDeviceExtensions{VK_KHR_SWAPCHAIN_EXTENSION_NAME};

std::vector<VkDeviceQueueCreateInfo> buildQueueCreateInfos(
    const std::set<std::uint32_t>& familyIndices,
                                                           const float& queuePriority)
{
    std::vector<VkDeviceQueueCreateInfo> queueInfos;
    queueInfos.reserve(familyIndices.size());

    for (std::uint32_t familyIndex : familyIndices) {
        VkDeviceQueueCreateInfo queueInfo{};
        queueInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queueInfo.queueFamilyIndex = familyIndex;
        queueInfo.queueCount = 1;
        queueInfo.pQueuePriorities = &queuePriority;
        queueInfos.push_back(queueInfo);
    }
    return queueInfos;
}

}

RenderDevice::~RenderDevice()
{
    destroy();
}

RenderDevice::RenderDevice(RenderDevice&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_graphicsQueue(std::exchange(other.m_graphicsQueue, VK_NULL_HANDLE))
    , m_transferQueue(std::exchange(other.m_transferQueue, VK_NULL_HANDLE))
    , m_presentQueue(std::exchange(other.m_presentQueue, VK_NULL_HANDLE))
{
}

RenderDevice& RenderDevice::operator=(RenderDevice&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_graphicsQueue = std::exchange(other.m_graphicsQueue, VK_NULL_HANDLE);
        m_transferQueue = std::exchange(other.m_transferQueue, VK_NULL_HANDLE);
        m_presentQueue = std::exchange(other.m_presentQueue, VK_NULL_HANDLE);
    }
    return *this;
}

void RenderDevice::destroy()
{
    if (m_device != VK_NULL_HANDLE) {
        vkDestroyDevice(m_device, nullptr);
        m_device = VK_NULL_HANDLE;
    }
    m_graphicsQueue = VK_NULL_HANDLE;
    m_transferQueue = VK_NULL_HANDLE;
    m_presentQueue = VK_NULL_HANDLE;
}

RenderDevice RenderDevice::create(VkPhysicalDevice physicalDevice,
                                  const QueueFamilies& queueFamilies)
{
    if (!queueFamilies.graphicsFamily.has_value() || !queueFamilies.presentFamily.has_value()) {
        return RenderDevice();
    }

    const std::uint32_t graphicsFamilyIndex = queueFamilies.graphicsFamily.value();
    const std::uint32_t transferFamilyIndex =
        queueFamilies.transferFamily.value_or(graphicsFamilyIndex);
    const std::uint32_t presentFamilyIndex = queueFamilies.presentFamily.value();
    const std::set<std::uint32_t> uniqueFamilyIndices{graphicsFamilyIndex, transferFamilyIndex,
                                                      presentFamilyIndex};

    const float queuePriority = kDefaultQueuePriority;
    const std::vector<VkDeviceQueueCreateInfo> queueInfos =
        buildQueueCreateInfos(uniqueFamilyIndices, queuePriority);

    VkPhysicalDeviceVulkan13Features vulkan13Features{};
    vulkan13Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
    vulkan13Features.dynamicRendering = VK_TRUE;

    VkPhysicalDeviceFeatures2 enabledFeatures{};
    enabledFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    enabledFeatures.pNext = &vulkan13Features;
    enabledFeatures.features.samplerAnisotropy = VK_TRUE;

    VkDeviceCreateInfo deviceInfo{};
    deviceInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    deviceInfo.queueCreateInfoCount = static_cast<std::uint32_t>(queueInfos.size());
    deviceInfo.pQueueCreateInfos = queueInfos.data();
    deviceInfo.enabledExtensionCount = static_cast<std::uint32_t>(kRequiredDeviceExtensions.size());
    deviceInfo.ppEnabledExtensionNames = kRequiredDeviceExtensions.data();
    deviceInfo.pNext = &enabledFeatures;

    VkDevice device = VK_NULL_HANDLE;
    if (vkCreateDevice(physicalDevice, &deviceInfo, nullptr, &device) != VK_SUCCESS) {
        return RenderDevice();
    }

    RenderDevice renderDevice;
    renderDevice.m_device = device;
    vkGetDeviceQueue(device, graphicsFamilyIndex, 0, &renderDevice.m_graphicsQueue);
    vkGetDeviceQueue(device, transferFamilyIndex, 0, &renderDevice.m_transferQueue);
    vkGetDeviceQueue(device, presentFamilyIndex, 0, &renderDevice.m_presentQueue);
    return renderDevice;
}

bool RenderDevice::isValid() const
{
    return m_device != VK_NULL_HANDLE;
}

VkDevice RenderDevice::getHandle() const
{
    return m_device;
}

VkQueue RenderDevice::getGraphicsQueue() const
{
    return m_graphicsQueue;
}

VkQueue RenderDevice::getTransferQueue() const
{
    return m_transferQueue;
}

VkQueue RenderDevice::getPresentQueue() const
{
    return m_presentQueue;
}

}
