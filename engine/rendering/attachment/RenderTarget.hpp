#pragma once

#include "rendering/drawing/FrameDrawContext.hpp"

#include <vulkan/vulkan.h>

namespace py3d::rendering::attachment {

struct RenderTarget {
    VkImage colorImage = VK_NULL_HANDLE;
    VkImageView colorImageView = VK_NULL_HANDLE;
    VkImage multisampledColorImage = VK_NULL_HANDLE;
    VkImageView multisampledColorImageView = VK_NULL_HANDLE;
    VkImage depthImage = VK_NULL_HANDLE;
    VkImageView depthImageView = VK_NULL_HANDLE;
    VkExtent2D imageExtent{};
    VkClearColorValue clearColor{};
};

void recordFrameCommands(const drawing::FrameDrawContext& context,
                         const RenderTarget& target,
                         const drawing::FrameRecorders& recorders);

}
