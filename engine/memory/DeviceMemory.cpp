#include "DeviceMemory.hpp"

#include "MemoryTypeSelector.hpp"

#include <utility>

namespace py3d::memory {

DeviceMemory::DeviceMemory(VkDevice device, VkDeviceMemory memory)
    : m_device(device)
    , m_memory(memory)
{
}

DeviceMemory::~DeviceMemory()
{
    destroy();
}

DeviceMemory::DeviceMemory(DeviceMemory&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_memory(std::exchange(other.m_memory, VK_NULL_HANDLE))
{
}

DeviceMemory& DeviceMemory::operator=(DeviceMemory&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_memory = std::exchange(other.m_memory, VK_NULL_HANDLE);
    }
    return *this;
}

void DeviceMemory::destroy()
{
    if (m_device != VK_NULL_HANDLE && m_memory != VK_NULL_HANDLE) {
        vkFreeMemory(m_device, m_memory, nullptr);
    }
    m_device = VK_NULL_HANDLE;
    m_memory = VK_NULL_HANDLE;
}

DeviceMemory DeviceMemory::allocate(const DeviceMemorySettings& settings)
{
    VkPhysicalDeviceMemoryProperties memoryProperties{};
    vkGetPhysicalDeviceMemoryProperties(settings.physicalDevice, &memoryProperties);

    const std::optional<std::uint32_t> memoryTypeIndex = selectMemoryType(
        memoryProperties, settings.requirements.memoryTypeBits, settings.requiredProperties);
    if (!memoryTypeIndex.has_value()) {
        return DeviceMemory();
    }

    VkMemoryAllocateInfo allocateInfo{};
    allocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocateInfo.allocationSize = settings.requirements.size;
    allocateInfo.memoryTypeIndex = memoryTypeIndex.value();

    VkDeviceMemory memory = VK_NULL_HANDLE;
    if (vkAllocateMemory(settings.device, &allocateInfo, nullptr, &memory) != VK_SUCCESS) {
        return DeviceMemory();
    }
    return DeviceMemory(settings.device, memory);
}

bool DeviceMemory::isValid() const
{
    return m_memory != VK_NULL_HANDLE;
}

VkDeviceMemory DeviceMemory::getHandle() const
{
    return m_memory;
}

}
