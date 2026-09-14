#pragma once

#include "rendering/attachment/ColorImage.hpp"
#include "rendering/attachment/DepthImage.hpp"
#include "rendering/drawing/FrameDrawContext.hpp"
#include "FrameSynchronization.hpp"
#include "rhi/CommandPool.hpp"
#include "rhi/presentation/Swapchain.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>

namespace py3d::rendering {

constexpr std::uint32_t kFramesInFlightCount = 2;

struct FrameRendererSettings {
    rhi::presentation::SwapchainSettings swapchainSettings;
    VkQueue graphicsQueue = VK_NULL_HANDLE;
    VkQueue presentQueue = VK_NULL_HANDLE;
    VkClearColorValue clearColor{};
    VkSampleCountFlagBits sampleCount = VK_SAMPLE_COUNT_1_BIT;
};

class FrameRenderer {
public:
    static FrameRenderer create(const FrameRendererSettings& settings);

    FrameRenderer() = default;
    ~FrameRenderer();

    FrameRenderer(const FrameRenderer&) = delete;
    FrameRenderer& operator=(const FrameRenderer&) = delete;
    FrameRenderer(FrameRenderer&& other) noexcept;
    FrameRenderer& operator=(FrameRenderer&& other) noexcept;

    bool isValid() const;
    const rhi::presentation::Swapchain& getSwapchain() const;
    bool renderFrame(VkExtent2D framebufferExtent, const drawing::FrameRecorders& recorders);

private:
    VkDevice getDevice() const;
    void waitUntilDeviceIdle() const;
    bool recordFrame(std::uint32_t imageIndex,
                     const drawing::FrameRecorders& recorders) const;
    bool submitFrame(std::uint32_t imageIndex) const;
    VkResult presentFrame(std::uint32_t imageIndex) const;
    bool recreateSwapchain(VkExtent2D framebufferExtent);

    FrameRendererSettings m_settings;
    rhi::presentation::Swapchain m_swapchain;
    memory::Image m_multisampledColorImage;
    memory::Image m_depthImage;
    rhi::CommandPool m_commandPool;
    FrameSynchronization m_synchronization;
    std::uint32_t m_frameIndex = 0;
};

}
