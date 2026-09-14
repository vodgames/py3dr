#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>

namespace py3d::binding {

struct UniformBufferBinding {
    VkDevice device = VK_NULL_HANDLE;
    std::uint32_t bindingIndex = 0;
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceSize sizeBytes = 0;
    VkDescriptorSet descriptorSet = VK_NULL_HANDLE;
};

struct TextureBinding {
    VkDevice device = VK_NULL_HANDLE;
    std::uint32_t bindingIndex = 0;
    VkImageView imageView = VK_NULL_HANDLE;
    VkSampler sampler = VK_NULL_HANDLE;
    VkDescriptorSet descriptorSet = VK_NULL_HANDLE;
};

bool writeUniformBufferDescriptor(const UniformBufferBinding& uniformBufferBinding);

bool writeTextureDescriptor(const TextureBinding& textureBinding);

}
