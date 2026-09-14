#include "DescriptorPool.hpp"

#include "DescriptorPoolSizes.hpp"

#include <utility>

namespace py3d::binding {

DescriptorPool::~DescriptorPool()
{
    destroy();
}

DescriptorPool::DescriptorPool(DescriptorPool&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_pool(std::exchange(other.m_pool, VK_NULL_HANDLE))
{
}

DescriptorPool& DescriptorPool::operator=(DescriptorPool&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_pool = std::exchange(other.m_pool, VK_NULL_HANDLE);
    }
    return *this;
}

void DescriptorPool::destroy()
{
    if (m_device != VK_NULL_HANDLE && m_pool != VK_NULL_HANDLE) {
        vkDestroyDescriptorPool(m_device, m_pool, nullptr);
    }
    m_pool = VK_NULL_HANDLE;
    m_device = VK_NULL_HANDLE;
}

DescriptorPool DescriptorPool::create(const DescriptorPoolSettings& settings)
{
    const std::vector<VkDescriptorPoolSize> poolSizes =
        computeDescriptorPoolSizes(settings.bindings, settings.setCount);
    if (settings.device == VK_NULL_HANDLE || poolSizes.empty()) {
        return DescriptorPool();
    }

    VkDescriptorPoolCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    createInfo.maxSets = settings.setCount;
    createInfo.poolSizeCount = static_cast<std::uint32_t>(poolSizes.size());
    createInfo.pPoolSizes = poolSizes.data();

    VkDescriptorPool poolHandle = VK_NULL_HANDLE;
    if (vkCreateDescriptorPool(settings.device, &createInfo, nullptr, &poolHandle) != VK_SUCCESS) {
        return DescriptorPool();
    }

    DescriptorPool result;
    result.m_device = settings.device;
    result.m_pool = poolHandle;
    return result;
}

bool DescriptorPool::isValid() const
{
    return m_pool != VK_NULL_HANDLE;
}

VkDescriptorPool DescriptorPool::getHandle() const
{
    return m_pool;
}

std::vector<VkDescriptorSet> DescriptorPool::allocateSets(VkDescriptorSetLayout layout,
                                                          std::uint32_t setCount) const
{
    if (!isValid() || layout == VK_NULL_HANDLE || setCount == 0) {
        return {};
    }

    const std::vector<VkDescriptorSetLayout> layouts(setCount, layout);

    VkDescriptorSetAllocateInfo allocateInfo{};
    allocateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocateInfo.descriptorPool = m_pool;
    allocateInfo.descriptorSetCount = setCount;
    allocateInfo.pSetLayouts = layouts.data();

    std::vector<VkDescriptorSet> descriptorSets(setCount, VK_NULL_HANDLE);
    if (vkAllocateDescriptorSets(m_device, &allocateInfo, descriptorSets.data()) != VK_SUCCESS) {
        return {};
    }
    return descriptorSets;
}

}
