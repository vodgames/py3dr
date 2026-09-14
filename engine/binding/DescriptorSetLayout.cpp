#include "DescriptorSetLayout.hpp"

#include <utility>

namespace py3d::binding {
namespace {

constexpr std::uint32_t kSingleDescriptorCount = 1;

}

VkDescriptorSetLayoutBinding describeFragmentBinding(std::uint32_t bindingIndex,
                                                    VkDescriptorType descriptorType)
{
    VkDescriptorSetLayoutBinding layoutBinding{};
    layoutBinding.binding = bindingIndex;
    layoutBinding.descriptorType = descriptorType;
    layoutBinding.descriptorCount = kSingleDescriptorCount;
    layoutBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    return layoutBinding;
}

DescriptorSetLayout::~DescriptorSetLayout()
{
    destroy();
}

DescriptorSetLayout::DescriptorSetLayout(DescriptorSetLayout&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_layout(std::exchange(other.m_layout, VK_NULL_HANDLE))
    , m_bindings(std::move(other.m_bindings))
{
}

DescriptorSetLayout& DescriptorSetLayout::operator=(DescriptorSetLayout&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_layout = std::exchange(other.m_layout, VK_NULL_HANDLE);
        m_bindings = std::move(other.m_bindings);
    }
    return *this;
}

void DescriptorSetLayout::destroy()
{
    if (m_device != VK_NULL_HANDLE && m_layout != VK_NULL_HANDLE) {
        vkDestroyDescriptorSetLayout(m_device, m_layout, nullptr);
    }
    m_layout = VK_NULL_HANDLE;
    m_device = VK_NULL_HANDLE;
    m_bindings.clear();
}

DescriptorSetLayout DescriptorSetLayout::create(const DescriptorSetLayoutSettings& settings)
{
    if (settings.device == VK_NULL_HANDLE || settings.bindings.empty()) {
        return DescriptorSetLayout();
    }

    VkDescriptorSetLayoutCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    createInfo.bindingCount = static_cast<std::uint32_t>(settings.bindings.size());
    createInfo.pBindings = settings.bindings.data();

    VkDescriptorSetLayout layoutHandle = VK_NULL_HANDLE;
    if (vkCreateDescriptorSetLayout(settings.device, &createInfo, nullptr, &layoutHandle) !=
        VK_SUCCESS) {
        return DescriptorSetLayout();
    }

    DescriptorSetLayout result;
    result.m_device = settings.device;
    result.m_layout = layoutHandle;
    result.m_bindings = settings.bindings;
    return result;
}

bool DescriptorSetLayout::isValid() const
{
    return m_layout != VK_NULL_HANDLE;
}

VkDescriptorSetLayout DescriptorSetLayout::getHandle() const
{
    return m_layout;
}

const std::vector<VkDescriptorSetLayoutBinding>& DescriptorSetLayout::getBindings() const
{
    return m_bindings;
}

}
