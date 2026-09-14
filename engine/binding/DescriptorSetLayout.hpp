#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::binding {

VkDescriptorSetLayoutBinding describeFragmentBinding(std::uint32_t bindingIndex,
                                                    VkDescriptorType descriptorType);

struct DescriptorSetLayoutSettings {
    VkDevice device = VK_NULL_HANDLE;
    std::vector<VkDescriptorSetLayoutBinding> bindings;
};

class DescriptorSetLayout {
public:
    static DescriptorSetLayout create(const DescriptorSetLayoutSettings& settings);

    DescriptorSetLayout() = default;
    ~DescriptorSetLayout();

    DescriptorSetLayout(const DescriptorSetLayout&) = delete;
    DescriptorSetLayout& operator=(const DescriptorSetLayout&) = delete;
    DescriptorSetLayout(DescriptorSetLayout&& other) noexcept;
    DescriptorSetLayout& operator=(DescriptorSetLayout&& other) noexcept;

    bool isValid() const;
    VkDescriptorSetLayout getHandle() const;
    const std::vector<VkDescriptorSetLayoutBinding>& getBindings() const;

private:
    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    VkDescriptorSetLayout m_layout = VK_NULL_HANDLE;
    std::vector<VkDescriptorSetLayoutBinding> m_bindings;
};

}
