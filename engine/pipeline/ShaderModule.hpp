#pragma once

#include "ShaderBinary.hpp"

#include <vulkan/vulkan.h>

namespace py3d::pipeline {

class ShaderModule {
public:
    static ShaderModule create(VkDevice device, const ShaderBinary& binary);

    ShaderModule() = default;
    ~ShaderModule();

    ShaderModule(const ShaderModule&) = delete;
    ShaderModule& operator=(const ShaderModule&) = delete;
    ShaderModule(ShaderModule&& other) noexcept;
    ShaderModule& operator=(ShaderModule&& other) noexcept;

    bool isValid() const;
    VkShaderModule getHandle() const;

private:
    ShaderModule(VkDevice device, VkShaderModule shaderModule);

    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    VkShaderModule m_shaderModule = VK_NULL_HANDLE;
};

}
