#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::pipeline {

struct VertexAttribute {
    std::uint32_t location = 0;
    VkFormat format = VK_FORMAT_UNDEFINED;
    std::uint32_t offsetBytes = 0;
};

struct VertexLayout {
    std::uint32_t strideBytes = 0;
    std::vector<VertexAttribute> attributes;
};

}
