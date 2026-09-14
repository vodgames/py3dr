#pragma once

#include "DeviceMemory.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>

namespace py3d::memory {

struct ImageSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkExtent2D extent{};
    VkFormat format = VK_FORMAT_UNDEFINED;
    VkImageUsageFlags usage = 0;
    VkImageAspectFlags aspect = 0;
    std::uint32_t mipLevelCount = 1;
    VkSampleCountFlagBits sampleCount = VK_SAMPLE_COUNT_1_BIT;
};

std::uint32_t computeMipLevelCount(VkExtent2D extent);

VkExtent2D computeNextMipExtent(VkExtent2D extent);

class Image {
public:
    static Image create(const ImageSettings& settings);

    Image() = default;
    ~Image();

    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;
    Image(Image&& other) noexcept;
    Image& operator=(Image&& other) noexcept;

    bool isValid() const;
    VkImage getHandle() const;
    VkImageView getImageView() const;
    VkFormat getFormat() const;
    VkExtent2D getExtent() const;
    std::uint32_t getMipLevelCount() const;

private:
    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    VkImage m_image = VK_NULL_HANDLE;
    DeviceMemory m_memory;
    VkImageView m_imageView = VK_NULL_HANDLE;
    VkFormat m_format = VK_FORMAT_UNDEFINED;
    VkExtent2D m_extent{};
    std::uint32_t m_mipLevelCount = 1;
};

}
