#include "Buffer.hpp"

#include <cstring>
#include <utility>

namespace py3d::memory {
namespace {

constexpr VkDeviceSize kWholeMemoryOffset = 0;

VkBuffer createBufferHandle(const BufferSettings& settings)
{
    VkBufferCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    createInfo.size = settings.sizeBytes;
    createInfo.usage = settings.usage;
    createInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    if (settings.queueFamilyIndices.size() > 1) {
        createInfo.sharingMode = VK_SHARING_MODE_CONCURRENT;
        createInfo.queueFamilyIndexCount =
            static_cast<std::uint32_t>(settings.queueFamilyIndices.size());
        createInfo.pQueueFamilyIndices = settings.queueFamilyIndices.data();
    }

    VkBuffer buffer = VK_NULL_HANDLE;
    if (vkCreateBuffer(settings.device, &createInfo, nullptr, &buffer) != VK_SUCCESS) {
        return VK_NULL_HANDLE;
    }
    return buffer;
}

}

Buffer::~Buffer()
{
    destroy();
}

Buffer::Buffer(Buffer&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_buffer(std::exchange(other.m_buffer, VK_NULL_HANDLE))
    , m_memory(std::move(other.m_memory))
    , m_sizeBytes(std::exchange(other.m_sizeBytes, 0))
{
}

Buffer& Buffer::operator=(Buffer&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_buffer = std::exchange(other.m_buffer, VK_NULL_HANDLE);
        m_memory = std::move(other.m_memory);
        m_sizeBytes = std::exchange(other.m_sizeBytes, 0);
    }
    return *this;
}

void Buffer::destroy()
{
    if (m_device != VK_NULL_HANDLE && m_buffer != VK_NULL_HANDLE) {
        vkDestroyBuffer(m_device, m_buffer, nullptr);
    }
    m_memory = DeviceMemory();
    m_buffer = VK_NULL_HANDLE;
    m_device = VK_NULL_HANDLE;
    m_sizeBytes = 0;
}

Buffer Buffer::create(const BufferSettings& settings)
{
    if (settings.device == VK_NULL_HANDLE || settings.sizeBytes == 0) {
        return Buffer();
    }

    const VkBuffer bufferHandle = createBufferHandle(settings);
    if (bufferHandle == VK_NULL_HANDLE) {
        return Buffer();
    }

    Buffer result;
    result.m_device = settings.device;
    result.m_buffer = bufferHandle;
    result.m_sizeBytes = settings.sizeBytes;

    VkMemoryRequirements requirements{};
    vkGetBufferMemoryRequirements(settings.device, bufferHandle, &requirements);
    result.m_memory = DeviceMemory::allocate(DeviceMemorySettings{
        settings.physicalDevice, settings.device, requirements, settings.memoryProperties});
    if (!result.m_memory.isValid()) {
        return Buffer();
    }

    if (vkBindBufferMemory(settings.device, bufferHandle, result.m_memory.getHandle(),
                           kWholeMemoryOffset) != VK_SUCCESS) {
        return Buffer();
    }
    return result;
}

bool Buffer::isValid() const
{
    return m_buffer != VK_NULL_HANDLE && m_memory.isValid();
}

VkBuffer Buffer::getHandle() const
{
    return m_buffer;
}

VkDeviceSize Buffer::getSizeBytes() const
{
    return m_sizeBytes;
}

bool Buffer::writeData(const void* data, VkDeviceSize sizeBytes) const
{
    if (!isValid() || data == nullptr || sizeBytes > m_sizeBytes) {
        return false;
    }

    void* mappedMemory = nullptr;
    if (vkMapMemory(m_device, m_memory.getHandle(), kWholeMemoryOffset, sizeBytes, 0,
                    &mappedMemory) != VK_SUCCESS) {
        return false;
    }
    std::memcpy(mappedMemory, data, static_cast<std::size_t>(sizeBytes));
    vkUnmapMemory(m_device, m_memory.getHandle());
    return true;
}

}
