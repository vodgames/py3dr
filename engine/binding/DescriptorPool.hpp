#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::binding {

struct DescriptorPoolSettings {
    VkDevice device = VK_NULL_HANDLE;
    std::vector<VkDescriptorSetLayoutBinding> bindings;
    std::uint32_t setCount = 0;
};

class DescriptorPool {
public:
    static DescriptorPool create(const DescriptorPoolSettings& settings);

    DescriptorPool() = default;
    ~DescriptorPool();

    DescriptorPool(const DescriptorPool&) = delete;
    DescriptorPool& operator=(const DescriptorPool&) = delete;
    DescriptorPool(DescriptorPool&& other) noexcept;
    DescriptorPool& operator=(DescriptorPool&& other) noexcept;

    bool isValid() const;
    VkDescriptorPool getHandle() const;
    std::vector<VkDescriptorSet> allocateSets(VkDescriptorSetLayout layout,
                                              std::uint32_t setCount) const;

private:
    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    VkDescriptorPool m_pool = VK_NULL_HANDLE;
};

}
