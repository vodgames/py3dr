#include "ShaderModule.hpp"

#include <utility>

namespace py3d::pipeline {

ShaderModule::ShaderModule(VkDevice device, VkShaderModule shaderModule)
    : m_device(device)
    , m_shaderModule(shaderModule)
{
}

ShaderModule::~ShaderModule()
{
    destroy();
}

ShaderModule::ShaderModule(ShaderModule&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_shaderModule(std::exchange(other.m_shaderModule, VK_NULL_HANDLE))
{
}

ShaderModule& ShaderModule::operator=(ShaderModule&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_shaderModule = std::exchange(other.m_shaderModule, VK_NULL_HANDLE);
    }
    return *this;
}

void ShaderModule::destroy()
{
    if (m_device != VK_NULL_HANDLE && m_shaderModule != VK_NULL_HANDLE) {
        vkDestroyShaderModule(m_device, m_shaderModule, nullptr);
    }
    m_device = VK_NULL_HANDLE;
    m_shaderModule = VK_NULL_HANDLE;
}

ShaderModule ShaderModule::create(VkDevice device, const ShaderBinary& binary)
{
    if (device == VK_NULL_HANDLE || binary.words.empty()) {
        return ShaderModule();
    }

    VkShaderModuleCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = binary.words.size() * sizeof(std::uint32_t);
    createInfo.pCode = binary.words.data();

    VkShaderModule shaderModule = VK_NULL_HANDLE;
    if (vkCreateShaderModule(device, &createInfo, nullptr, &shaderModule) != VK_SUCCESS) {
        return ShaderModule();
    }
    return ShaderModule(device, shaderModule);
}

bool ShaderModule::isValid() const
{
    return m_shaderModule != VK_NULL_HANDLE;
}

VkShaderModule ShaderModule::getHandle() const
{
    return m_shaderModule;
}

}
