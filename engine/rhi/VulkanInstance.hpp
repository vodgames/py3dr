#pragma once

#include <vulkan/vulkan.h>

#include <vector>

namespace py3d::rhi {

class VulkanInstance {
public:
    static VulkanInstance create(const std::vector<const char*>& requiredExtensions);

    VulkanInstance() = default;
    ~VulkanInstance();

    VulkanInstance(const VulkanInstance&) = delete;
    VulkanInstance& operator=(const VulkanInstance&) = delete;
    VulkanInstance(VulkanInstance&& other) noexcept;
    VulkanInstance& operator=(VulkanInstance&& other) noexcept;

    bool isValid() const;
    bool hasValidationLayers() const;
    VkInstance getHandle() const;

private:
    VulkanInstance(VkInstance instance, bool hasValidationLayers);

    VkInstance m_instance = VK_NULL_HANDLE;
    bool m_hasValidationLayers = false;
};

}
