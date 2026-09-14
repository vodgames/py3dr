#include "DescriptorPoolSizes.hpp"

#include <map>

namespace py3d::binding {
namespace {

std::map<VkDescriptorType, std::uint32_t> countDescriptorsByType(
    const std::vector<VkDescriptorSetLayoutBinding>& bindings, std::uint32_t setCount)
{
    std::map<VkDescriptorType, std::uint32_t> countsByType;
    for (const VkDescriptorSetLayoutBinding& binding : bindings) {
        const std::uint32_t descriptorCount = binding.descriptorCount * setCount;
        if (descriptorCount > 0) {
            countsByType[binding.descriptorType] += descriptorCount;
        }
    }
    return countsByType;
}

}

std::vector<VkDescriptorPoolSize> computeDescriptorPoolSizes(
    const std::vector<VkDescriptorSetLayoutBinding>& bindings, std::uint32_t setCount)
{
    const std::map<VkDescriptorType, std::uint32_t> countsByType =
        countDescriptorsByType(bindings, setCount);

    std::vector<VkDescriptorPoolSize> poolSizes;
    poolSizes.reserve(countsByType.size());
    for (const std::pair<const VkDescriptorType, std::uint32_t>& countByType : countsByType) {
        poolSizes.push_back(VkDescriptorPoolSize{countByType.first, countByType.second});
    }
    return poolSizes;
}

}
