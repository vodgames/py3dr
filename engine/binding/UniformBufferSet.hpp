#pragma once

#include "memory/Buffer.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::binding {

struct UniformBufferSetSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkDeviceSize blockSizeBytes = 0;
    std::uint32_t bindingIndex = 0;
    std::vector<VkDescriptorSet> descriptorSets;
    std::vector<std::uint32_t> queueFamilyIndices;
};

class UniformBufferSet {
public:
    static UniformBufferSet create(const UniformBufferSetSettings& settings);

    UniformBufferSet() = default;

    UniformBufferSet(const UniformBufferSet&) = delete;
    UniformBufferSet& operator=(const UniformBufferSet&) = delete;
    UniformBufferSet(UniformBufferSet&&) noexcept = default;
    UniformBufferSet& operator=(UniformBufferSet&&) noexcept = default;

    bool isValid() const;
    const std::vector<VkDescriptorSet>& getDescriptorSetHandles() const;

    template <typename BlockType>
    bool update(std::uint32_t bufferIndex, const BlockType& block) const
    {
        return writeBlock(bufferIndex, &block, sizeof(BlockType));
    }

private:
    bool writeBlock(std::uint32_t bufferIndex, const void* data, VkDeviceSize sizeBytes) const;

    std::vector<memory::Buffer> m_buffers;
    std::vector<VkDescriptorSet> m_descriptorSets;
    VkDeviceSize m_blockSizeBytes = 0;
};

}
