#include "UniformBufferSet.hpp"

#include "DescriptorWrites.hpp"

#include <utility>

namespace py3d::binding {
namespace {

constexpr VkMemoryPropertyFlags kHostWritableProperties =
    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

std::vector<memory::Buffer> createUniformBuffers(const UniformBufferSetSettings& settings)
{
    std::vector<memory::Buffer> buffers;
    buffers.reserve(settings.descriptorSets.size());
    for (std::size_t bufferIndex = 0; bufferIndex < settings.descriptorSets.size(); ++bufferIndex) {
        memory::Buffer buffer = memory::Buffer::create(memory::BufferSettings{
            settings.physicalDevice, settings.device, settings.blockSizeBytes,
            VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, kHostWritableProperties,
            settings.queueFamilyIndices});
        if (!buffer.isValid()) {
            return {};
        }
        buffers.push_back(std::move(buffer));
    }
    return buffers;
}

bool bindBuffersToDescriptorSets(const UniformBufferSetSettings& settings,
                                 const std::vector<memory::Buffer>& buffers)
{
    for (std::size_t setIndex = 0; setIndex < buffers.size(); ++setIndex) {
        if (!writeUniformBufferDescriptor(UniformBufferBinding{
                settings.device, settings.bindingIndex, buffers[setIndex].getHandle(),
                settings.blockSizeBytes, settings.descriptorSets[setIndex]})) {
            return false;
        }
    }
    return true;
}

}

UniformBufferSet UniformBufferSet::create(const UniformBufferSetSettings& settings)
{
    if (settings.device == VK_NULL_HANDLE || settings.blockSizeBytes == 0 ||
        settings.descriptorSets.empty()) {
        return UniformBufferSet();
    }

    std::vector<memory::Buffer> buffers = createUniformBuffers(settings);
    if (buffers.empty()) {
        return UniformBufferSet();
    }

    if (!bindBuffersToDescriptorSets(settings, buffers)) {
        return UniformBufferSet();
    }

    UniformBufferSet result;
    result.m_buffers = std::move(buffers);
    result.m_descriptorSets = settings.descriptorSets;
    result.m_blockSizeBytes = settings.blockSizeBytes;
    return result;
}

bool UniformBufferSet::isValid() const
{
    return !m_buffers.empty() && m_buffers.size() == m_descriptorSets.size();
}

const std::vector<VkDescriptorSet>& UniformBufferSet::getDescriptorSetHandles() const
{
    return m_descriptorSets;
}

bool UniformBufferSet::writeBlock(std::uint32_t bufferIndex,
                                  const void* data,
                                  VkDeviceSize sizeBytes) const
{
    if (bufferIndex >= m_buffers.size() || sizeBytes != m_blockSizeBytes) {
        return false;
    }
    return m_buffers[bufferIndex].writeData(data, sizeBytes);
}

}
