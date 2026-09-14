#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::rendering {

struct FrameSynchronizationSettings {
    VkDevice device = VK_NULL_HANDLE;
    std::uint32_t framesInFlightCount = 0;
    std::uint32_t swapchainImageCount = 0;
};

class FrameSynchronization {
public:
    static FrameSynchronization create(const FrameSynchronizationSettings& settings);

    FrameSynchronization() = default;
    ~FrameSynchronization();

    FrameSynchronization(const FrameSynchronization&) = delete;
    FrameSynchronization& operator=(const FrameSynchronization&) = delete;
    FrameSynchronization(FrameSynchronization&& other) noexcept;
    FrameSynchronization& operator=(FrameSynchronization&& other) noexcept;

    bool isValid() const;
    VkSemaphore getImageAvailableSemaphore(std::uint32_t frameIndex) const;
    VkSemaphore getRenderFinishedSemaphore(std::uint32_t imageIndex) const;
    VkFence getInFlightFence(std::uint32_t frameIndex) const;

private:
    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    std::vector<VkSemaphore> m_imageAvailableSemaphores;
    std::vector<VkSemaphore> m_renderFinishedSemaphores;
    std::vector<VkFence> m_inFlightFences;
};

}
