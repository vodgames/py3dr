#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::binding {

std::vector<VkDescriptorPoolSize> computeDescriptorPoolSizes(
    const std::vector<VkDescriptorSetLayoutBinding>& bindings,
    std::uint32_t setCount);

}
