#include "FrameRenderer.hpp"

#include "FramePresentationPolicy.hpp"
#include "attachment/RenderTarget.hpp"

#include <limits>
#include <utility>

namespace py3d::rendering {
namespace {

constexpr std::uint64_t kNoTimeoutNanoseconds = std::numeric_limits<std::uint64_t>::max();
constexpr std::uint32_t kSingleObjectCount = 1;
constexpr VkPipelineStageFlags kColorWriteWaitStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

}

FrameRenderer::~FrameRenderer()
{
    waitUntilDeviceIdle();
}

FrameRenderer::FrameRenderer(FrameRenderer&& other) noexcept
    : m_settings(std::exchange(other.m_settings, FrameRendererSettings{}))
    , m_swapchain(std::move(other.m_swapchain))
    , m_multisampledColorImage(std::move(other.m_multisampledColorImage))
    , m_depthImage(std::move(other.m_depthImage))
    , m_commandPool(std::move(other.m_commandPool))
    , m_synchronization(std::move(other.m_synchronization))
    , m_frameIndex(std::exchange(other.m_frameIndex, 0))
{
}

FrameRenderer& FrameRenderer::operator=(FrameRenderer&& other) noexcept
{
    if (this != &other) {
        waitUntilDeviceIdle();
        m_settings = std::exchange(other.m_settings, FrameRendererSettings{});
        m_swapchain = std::move(other.m_swapchain);
        m_multisampledColorImage = std::move(other.m_multisampledColorImage);
        m_depthImage = std::move(other.m_depthImage);
        m_commandPool = std::move(other.m_commandPool);
        m_synchronization = std::move(other.m_synchronization);
        m_frameIndex = std::exchange(other.m_frameIndex, 0);
    }
    return *this;
}

FrameRenderer FrameRenderer::create(const FrameRendererSettings& settings)
{
    if (!settings.swapchainSettings.queueFamilies.graphicsFamily.has_value()) {
        return FrameRenderer();
    }

    FrameRenderer renderer;
    renderer.m_settings = settings;
    renderer.m_commandPool = rhi::CommandPool::create(
        rhi::CommandPoolSettings{settings.swapchainSettings.device,
                                 settings.swapchainSettings.queueFamilies.graphicsFamily.value(),
                                 kFramesInFlightCount});
    if (!renderer.recreateSwapchain(settings.swapchainSettings.framebufferExtent)) {
        return FrameRenderer();
    }
    if (!renderer.isValid()) {
        return FrameRenderer();
    }
    return renderer;
}

bool FrameRenderer::isValid() const
{
    return m_swapchain.isValid() && m_depthImage.isValid() && m_commandPool.isValid() &&
           m_synchronization.isValid();
}

const rhi::presentation::Swapchain& FrameRenderer::getSwapchain() const
{
    return m_swapchain;
}

VkDevice FrameRenderer::getDevice() const
{
    return m_settings.swapchainSettings.device;
}

void FrameRenderer::waitUntilDeviceIdle() const
{
    if (getDevice() != VK_NULL_HANDLE) {
        vkDeviceWaitIdle(getDevice());
    }
}

bool FrameRenderer::recordFrame(std::uint32_t imageIndex,
                                const drawing::FrameRecorders& recorders) const
{
    const VkCommandBuffer commandBuffer = m_commandPool.getCommandBuffer(m_frameIndex);
    if (commandBuffer == VK_NULL_HANDLE || imageIndex >= m_swapchain.getImageCount()) {
        return false;
    }
    if (vkResetCommandBuffer(commandBuffer, 0) != VK_SUCCESS) {
        return false;
    }

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
        return false;
    }

    attachment::recordFrameCommands(
        drawing::FrameDrawContext{commandBuffer, m_swapchain.getImageExtent(), m_frameIndex},
        attachment::RenderTarget{m_swapchain.getImages()[imageIndex],
                                 m_swapchain.getImageViews()[imageIndex],
                                 m_multisampledColorImage.getHandle(),
                                 m_multisampledColorImage.getImageView(),
                                 m_depthImage.getHandle(),
                                 m_depthImage.getImageView(),
                                 m_swapchain.getImageExtent(),
                                 m_settings.clearColor},
        recorders);

    return vkEndCommandBuffer(commandBuffer) == VK_SUCCESS;
}

bool FrameRenderer::submitFrame(std::uint32_t imageIndex) const
{
    const VkCommandBuffer commandBuffer = m_commandPool.getCommandBuffer(m_frameIndex);
    const VkSemaphore waitSemaphore = m_synchronization.getImageAvailableSemaphore(m_frameIndex);
    const VkSemaphore signalSemaphore = m_synchronization.getRenderFinishedSemaphore(imageIndex);

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.waitSemaphoreCount = kSingleObjectCount;
    submitInfo.pWaitSemaphores = &waitSemaphore;
    submitInfo.pWaitDstStageMask = &kColorWriteWaitStage;
    submitInfo.commandBufferCount = kSingleObjectCount;
    submitInfo.pCommandBuffers = &commandBuffer;
    submitInfo.signalSemaphoreCount = kSingleObjectCount;
    submitInfo.pSignalSemaphores = &signalSemaphore;

    const VkFence inFlightFence = m_synchronization.getInFlightFence(m_frameIndex);
    return vkQueueSubmit(m_settings.graphicsQueue, kSingleObjectCount, &submitInfo,
                         inFlightFence) == VK_SUCCESS;
}

VkResult FrameRenderer::presentFrame(std::uint32_t imageIndex) const
{
    const VkSemaphore waitSemaphore = m_synchronization.getRenderFinishedSemaphore(imageIndex);
    const VkSwapchainKHR swapchain = m_swapchain.getHandle();

    VkPresentInfoKHR presentInfo{};
    presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    presentInfo.waitSemaphoreCount = kSingleObjectCount;
    presentInfo.pWaitSemaphores = &waitSemaphore;
    presentInfo.swapchainCount = kSingleObjectCount;
    presentInfo.pSwapchains = &swapchain;
    presentInfo.pImageIndices = &imageIndex;

    return vkQueuePresentKHR(m_settings.presentQueue, &presentInfo);
}

bool FrameRenderer::recreateSwapchain(VkExtent2D framebufferExtent)
{
    waitUntilDeviceIdle();

    rhi::presentation::SwapchainSettings swapchainSettings = m_settings.swapchainSettings;
    swapchainSettings.framebufferExtent = framebufferExtent;
    swapchainSettings.oldSwapchain = m_swapchain.getHandle();

    m_swapchain = rhi::presentation::Swapchain::create(swapchainSettings);
    if (!m_swapchain.isValid()) {
        return false;
    }

    m_multisampledColorImage = attachment::createColorImage(attachment::ColorImageSettings{
        swapchainSettings.physicalDevice, swapchainSettings.device, m_swapchain.getImageExtent(),
        m_swapchain.getImageFormat(), m_settings.sampleCount});
    m_depthImage = attachment::createDepthImage(
        attachment::DepthImageSettings{swapchainSettings.physicalDevice, swapchainSettings.device,
                                       m_swapchain.getImageExtent(), m_settings.sampleCount});
    m_synchronization = FrameSynchronization::create(FrameSynchronizationSettings{
        getDevice(), kFramesInFlightCount, m_swapchain.getImageCount()});
    m_frameIndex = 0;
    return m_depthImage.isValid() && m_synchronization.isValid();
}

bool FrameRenderer::renderFrame(VkExtent2D framebufferExtent,
                                const drawing::FrameRecorders& recorders)
{
    if (!isValid()) {
        return false;
    }

    const VkFence inFlightFence = m_synchronization.getInFlightFence(m_frameIndex);
    if (vkWaitForFences(getDevice(), kSingleObjectCount, &inFlightFence, VK_TRUE,
                        kNoTimeoutNanoseconds) != VK_SUCCESS) {
        return false;
    }

    std::uint32_t imageIndex = 0;
    const VkResult acquireResult = vkAcquireNextImageKHR(
        getDevice(), m_swapchain.getHandle(), kNoTimeoutNanoseconds,
        m_synchronization.getImageAvailableSemaphore(m_frameIndex), VK_NULL_HANDLE, &imageIndex);
    if (acquireResult == VK_ERROR_OUT_OF_DATE_KHR) {
        return recreateSwapchain(framebufferExtent);
    }
    if (isFatalPresentationResult(acquireResult)) {
        return false;
    }

    if (vkResetFences(getDevice(), kSingleObjectCount, &inFlightFence) != VK_SUCCESS) {
        return false;
    }
    if (!recordFrame(imageIndex, recorders) || !submitFrame(imageIndex)) {
        return false;
    }

    const VkResult presentResult = presentFrame(imageIndex);
    m_frameIndex = nextFrameIndex(m_frameIndex, kFramesInFlightCount);
    if (shouldRecreateSwapchain(presentResult, m_swapchain.getImageExtent(), framebufferExtent)) {
        return recreateSwapchain(framebufferExtent);
    }
    return !isFatalPresentationResult(presentResult);
}

}
