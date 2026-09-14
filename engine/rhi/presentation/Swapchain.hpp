#pragma once

#include "rhi/device/QueueFamilies.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::rhi::presentation {

struct SwapchainSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    device::QueueFamilies queueFamilies;
    VkExtent2D framebufferExtent{};
    VkSwapchainKHR oldSwapchain = VK_NULL_HANDLE;
};

class Swapchain {
public:
    static Swapchain create(const SwapchainSettings& settings);

    Swapchain() = default;
    ~Swapchain();

    Swapchain(const Swapchain&) = delete;
    Swapchain& operator=(const Swapchain&) = delete;
    Swapchain(Swapchain&& other) noexcept;
    Swapchain& operator=(Swapchain&& other) noexcept;

    bool isValid() const;
    VkSwapchainKHR getHandle() const;
    VkFormat getImageFormat() const;
    VkExtent2D getImageExtent() const;
    std::uint32_t getImageCount() const;
    const std::vector<VkImage>& getImages() const;
    const std::vector<VkImageView>& getImageViews() const;

private:
    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    VkSwapchainKHR m_swapchain = VK_NULL_HANDLE;
    VkFormat m_imageFormat = VK_FORMAT_UNDEFINED;
    VkExtent2D m_imageExtent{};
    std::vector<VkImage> m_images;
    std::vector<VkImageView> m_imageViews;
};

}
