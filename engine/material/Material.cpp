#include "Material.hpp"

#include "binding/DescriptorWrites.hpp"

#include <utility>

namespace py3d::material {
namespace {

constexpr std::uint32_t kUniformBindingIndex = 0;
constexpr std::uint32_t kTextureBindingIndex = 1;
constexpr VkMemoryPropertyFlags kHostWritableProperties =
    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

memory::Buffer createUniformBuffer(const MaterialSettings& settings)
{
    memory::Buffer buffer = memory::Buffer::create(
        memory::BufferSettings{settings.physicalDevice, settings.device, sizeof(MaterialUniforms),
                               VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, kHostWritableProperties, {}});
    if (!buffer.isValid() || !buffer.writeData(&settings.uniforms, sizeof(MaterialUniforms))) {
        return memory::Buffer();
    }
    return buffer;
}

bool bindDescriptors(const MaterialSettings& settings, VkBuffer uniformBuffer)
{
    return binding::writeUniformBufferDescriptor(
               binding::UniformBufferBinding{settings.device, kUniformBindingIndex, uniformBuffer,
                                             sizeof(MaterialUniforms), settings.descriptorSet}) &&
           binding::writeTextureDescriptor(binding::TextureBinding{
               settings.device, kTextureBindingIndex, settings.textureImageView,
               settings.textureSampler, settings.descriptorSet});
}

}

Material Material::create(const MaterialSettings& settings)
{
    if (settings.device == VK_NULL_HANDLE || settings.descriptorSet == VK_NULL_HANDLE) {
        return Material();
    }

    memory::Buffer uniformBuffer = createUniformBuffer(settings);
    if (!uniformBuffer.isValid() || !bindDescriptors(settings, uniformBuffer.getHandle())) {
        return Material();
    }

    Material result;
    result.m_uniformBuffer = std::move(uniformBuffer);
    result.m_descriptorSet = settings.descriptorSet;
    return result;
}

bool Material::isValid() const
{
    return m_descriptorSet != VK_NULL_HANDLE && m_uniformBuffer.isValid();
}

VkDescriptorSet Material::getDescriptorSetHandle() const
{
    return m_descriptorSet;
}

}
