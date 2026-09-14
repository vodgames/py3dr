#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>

namespace py3d::rendering {

bool isRenderableExtent(VkExtent2D extent);

bool isFatalPresentationResult(VkResult presentationResult);

bool shouldRecreateSwapchain(VkResult presentationResult,
                             VkExtent2D swapchainExtent,
                             VkExtent2D framebufferExtent);

std::uint32_t nextFrameIndex(std::uint32_t currentFrameIndex, std::uint32_t framesInFlightCount);

}
