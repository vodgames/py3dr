#include "FramePresentationPolicy.hpp"

namespace py3d::rendering {
namespace {

bool isSameExtent(VkExtent2D firstExtent, VkExtent2D secondExtent)
{
    return firstExtent.width == secondExtent.width && firstExtent.height == secondExtent.height;
}

bool isOutdatedPresentationResult(VkResult presentationResult)
{
    return presentationResult == VK_ERROR_OUT_OF_DATE_KHR ||
           presentationResult == VK_SUBOPTIMAL_KHR;
}

}

bool isRenderableExtent(VkExtent2D extent)
{
    return extent.width > 0 && extent.height > 0;
}

bool isFatalPresentationResult(VkResult presentationResult)
{
    return presentationResult != VK_SUCCESS && !isOutdatedPresentationResult(presentationResult);
}

bool shouldRecreateSwapchain(VkResult presentationResult,
                             VkExtent2D swapchainExtent,
                             VkExtent2D framebufferExtent)
{
    if (isOutdatedPresentationResult(presentationResult)) {
        return true;
    }
    if (isFatalPresentationResult(presentationResult)) {
        return false;
    }
    return isRenderableExtent(framebufferExtent) &&
           !isSameExtent(swapchainExtent, framebufferExtent);
}

std::uint32_t nextFrameIndex(std::uint32_t currentFrameIndex, std::uint32_t framesInFlightCount)
{
    if (framesInFlightCount == 0) {
        return 0;
    }
    return (currentFrameIndex + 1) % framesInFlightCount;
}

}
