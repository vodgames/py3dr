#include "FrameSynchronization.hpp"

#include <utility>

namespace py3d::rendering {
namespace {

std::vector<VkSemaphore> createSemaphores(VkDevice device, std::uint32_t semaphoreCount)
{
    VkSemaphoreCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    std::vector<VkSemaphore> semaphores;
    semaphores.reserve(semaphoreCount);
    for (std::uint32_t index = 0; index < semaphoreCount; ++index) {
        VkSemaphore semaphore = VK_NULL_HANDLE;
        if (vkCreateSemaphore(device, &createInfo, nullptr, &semaphore) != VK_SUCCESS) {
            for (VkSemaphore createdSemaphore : semaphores) {
                vkDestroySemaphore(device, createdSemaphore, nullptr);
            }
            return {};
        }
        semaphores.push_back(semaphore);
    }
    return semaphores;
}

std::vector<VkFence> createSignaledFences(VkDevice device, std::uint32_t fenceCount)
{
    VkFenceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    createInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    std::vector<VkFence> fences;
    fences.reserve(fenceCount);
    for (std::uint32_t index = 0; index < fenceCount; ++index) {
        VkFence fence = VK_NULL_HANDLE;
        if (vkCreateFence(device, &createInfo, nullptr, &fence) != VK_SUCCESS) {
            for (VkFence createdFence : fences) {
                vkDestroyFence(device, createdFence, nullptr);
            }
            return {};
        }
        fences.push_back(fence);
    }
    return fences;
}

template <typename HandleType>
HandleType findHandleAt(const std::vector<HandleType>& handles, std::uint32_t index)
{
    if (index >= handles.size()) {
        return HandleType{};
    }
    return handles[index];
}

}

FrameSynchronization::~FrameSynchronization()
{
    destroy();
}

FrameSynchronization::FrameSynchronization(FrameSynchronization&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_imageAvailableSemaphores(std::move(other.m_imageAvailableSemaphores))
    , m_renderFinishedSemaphores(std::move(other.m_renderFinishedSemaphores))
    , m_inFlightFences(std::move(other.m_inFlightFences))
{
    other.m_imageAvailableSemaphores.clear();
    other.m_renderFinishedSemaphores.clear();
    other.m_inFlightFences.clear();
}

FrameSynchronization& FrameSynchronization::operator=(FrameSynchronization&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_imageAvailableSemaphores = std::move(other.m_imageAvailableSemaphores);
        m_renderFinishedSemaphores = std::move(other.m_renderFinishedSemaphores);
        m_inFlightFences = std::move(other.m_inFlightFences);
        other.m_imageAvailableSemaphores.clear();
        other.m_renderFinishedSemaphores.clear();
        other.m_inFlightFences.clear();
    }
    return *this;
}

void FrameSynchronization::destroy()
{
    if (m_device != VK_NULL_HANDLE) {
        for (VkSemaphore semaphore : m_imageAvailableSemaphores) {
            vkDestroySemaphore(m_device, semaphore, nullptr);
        }
        for (VkSemaphore semaphore : m_renderFinishedSemaphores) {
            vkDestroySemaphore(m_device, semaphore, nullptr);
        }
        for (VkFence fence : m_inFlightFences) {
            vkDestroyFence(m_device, fence, nullptr);
        }
    }
    m_imageAvailableSemaphores.clear();
    m_renderFinishedSemaphores.clear();
    m_inFlightFences.clear();
    m_device = VK_NULL_HANDLE;
}

FrameSynchronization FrameSynchronization::create(const FrameSynchronizationSettings& settings)
{
    if (settings.device == VK_NULL_HANDLE || settings.framesInFlightCount == 0 ||
        settings.swapchainImageCount == 0) {
        return FrameSynchronization();
    }

    FrameSynchronization result;
    result.m_device = settings.device;
    result.m_imageAvailableSemaphores =
        createSemaphores(settings.device, settings.framesInFlightCount);
    result.m_renderFinishedSemaphores =
        createSemaphores(settings.device, settings.swapchainImageCount);
    result.m_inFlightFences = createSignaledFences(settings.device, settings.framesInFlightCount);
    if (!result.isValid()) {
        return FrameSynchronization();
    }
    return result;
}

bool FrameSynchronization::isValid() const
{
    return m_device != VK_NULL_HANDLE && !m_imageAvailableSemaphores.empty() &&
           !m_renderFinishedSemaphores.empty() && !m_inFlightFences.empty();
}

VkSemaphore FrameSynchronization::getImageAvailableSemaphore(std::uint32_t frameIndex) const
{
    return findHandleAt(m_imageAvailableSemaphores, frameIndex);
}

VkSemaphore FrameSynchronization::getRenderFinishedSemaphore(std::uint32_t imageIndex) const
{
    return findHandleAt(m_renderFinishedSemaphores, imageIndex);
}

VkFence FrameSynchronization::getInFlightFence(std::uint32_t frameIndex) const
{
    return findHandleAt(m_inFlightFences, frameIndex);
}

}
