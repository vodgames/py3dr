#include "DescriptorWrites.hpp"

namespace py3d::binding {
namespace {

constexpr std::uint32_t kFirstArrayElement = 0;
constexpr std::uint32_t kSingleObjectCount = 1;
constexpr std::uint32_t kNoDescriptorCopies = 0;
constexpr VkDeviceSize kBlockOffset = 0;

VkWriteDescriptorSet buildDescriptorWrite(VkDescriptorSet descriptorSet,
                                          std::uint32_t bindingIndex,
                                          VkDescriptorType descriptorType)
{
    VkWriteDescriptorSet descriptorWrite{};
    descriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    descriptorWrite.dstSet = descriptorSet;
    descriptorWrite.dstBinding = bindingIndex;
    descriptorWrite.dstArrayElement = kFirstArrayElement;
    descriptorWrite.descriptorCount = kSingleObjectCount;
    descriptorWrite.descriptorType = descriptorType;
    return descriptorWrite;
}

void submitDescriptorWrite(VkDevice device, const VkWriteDescriptorSet& descriptorWrite)
{
    vkUpdateDescriptorSets(device, kSingleObjectCount, &descriptorWrite, kNoDescriptorCopies,
                           nullptr);
}

}

bool writeUniformBufferDescriptor(const UniformBufferBinding& uniformBufferBinding)
{
    if (uniformBufferBinding.device == VK_NULL_HANDLE ||
        uniformBufferBinding.buffer == VK_NULL_HANDLE ||
        uniformBufferBinding.descriptorSet == VK_NULL_HANDLE ||
        uniformBufferBinding.sizeBytes == 0) {
        return false;
    }

    const VkDescriptorBufferInfo bufferInfo{uniformBufferBinding.buffer, kBlockOffset,
                                            uniformBufferBinding.sizeBytes};
    VkWriteDescriptorSet descriptorWrite =
        buildDescriptorWrite(uniformBufferBinding.descriptorSet, uniformBufferBinding.bindingIndex,
                             VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER);
    descriptorWrite.pBufferInfo = &bufferInfo;

    submitDescriptorWrite(uniformBufferBinding.device, descriptorWrite);
    return true;
}

bool writeTextureDescriptor(const TextureBinding& textureBinding)
{
    if (textureBinding.device == VK_NULL_HANDLE || textureBinding.imageView == VK_NULL_HANDLE ||
        textureBinding.sampler == VK_NULL_HANDLE ||
        textureBinding.descriptorSet == VK_NULL_HANDLE) {
        return false;
    }

    const VkDescriptorImageInfo imageInfo{textureBinding.sampler, textureBinding.imageView,
                                          VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
    VkWriteDescriptorSet descriptorWrite =
        buildDescriptorWrite(textureBinding.descriptorSet, textureBinding.bindingIndex,
                             VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER);
    descriptorWrite.pImageInfo = &imageInfo;

    submitDescriptorWrite(textureBinding.device, descriptorWrite);
    return true;
}

}
