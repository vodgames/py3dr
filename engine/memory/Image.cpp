#include "Image.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace py3d::memory {
namespace {

constexpr std::uint32_t kSingleLevelCount = 1;
constexpr std::uint32_t kSingleDepthLayer = 1;
constexpr VkDeviceSize kWholeMemoryOffset = 0;
constexpr std::uint32_t kSmallestMipExtent = 1;

VkImage createImageHandle(const ImageSettings& settings)
{
    VkImageCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    createInfo.imageType = VK_IMAGE_TYPE_2D;
    createInfo.format = settings.format;
    createInfo.extent = VkExtent3D{settings.extent.width, settings.extent.height,
                                   kSingleDepthLayer};
    createInfo.mipLevels = settings.mipLevelCount;
    createInfo.arrayLayers = kSingleLevelCount;
    createInfo.samples = settings.sampleCount;
    createInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    createInfo.usage = settings.usage;
    createInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    createInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImage image = VK_NULL_HANDLE;
    if (vkCreateImage(settings.device, &createInfo, nullptr, &image) != VK_SUCCESS) {
        return VK_NULL_HANDLE;
    }
    return image;
}

VkImageView createImageViewHandle(const ImageSettings& settings, VkImage image)
{
    VkImageViewCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    createInfo.image = image;
    createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    createInfo.format = settings.format;
    createInfo.subresourceRange.aspectMask = settings.aspect;
    createInfo.subresourceRange.levelCount = settings.mipLevelCount;
    createInfo.subresourceRange.layerCount = kSingleLevelCount;

    VkImageView imageView = VK_NULL_HANDLE;
    if (vkCreateImageView(settings.device, &createInfo, nullptr, &imageView) != VK_SUCCESS) {
        return VK_NULL_HANDLE;
    }
    return imageView;
}

}

std::uint32_t computeMipLevelCount(VkExtent2D extent)
{
    const std::uint32_t largestSide = std::max(extent.width, extent.height);
    if (largestSide == 0) {
        return 0;
    }
    return static_cast<std::uint32_t>(std::floor(std::log2(largestSide))) + kSingleLevelCount;
}

VkExtent2D computeNextMipExtent(VkExtent2D extent)
{
    return VkExtent2D{std::max(extent.width / 2, kSmallestMipExtent),
                      std::max(extent.height / 2, kSmallestMipExtent)};
}

Image::~Image()
{
    destroy();
}

Image::Image(Image&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_image(std::exchange(other.m_image, VK_NULL_HANDLE))
    , m_memory(std::move(other.m_memory))
    , m_imageView(std::exchange(other.m_imageView, VK_NULL_HANDLE))
    , m_format(std::exchange(other.m_format, VK_FORMAT_UNDEFINED))
    , m_extent(std::exchange(other.m_extent, VkExtent2D{}))
    , m_mipLevelCount(std::exchange(other.m_mipLevelCount, kSingleLevelCount))
{
}

Image& Image::operator=(Image&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_image = std::exchange(other.m_image, VK_NULL_HANDLE);
        m_memory = std::move(other.m_memory);
        m_imageView = std::exchange(other.m_imageView, VK_NULL_HANDLE);
        m_format = std::exchange(other.m_format, VK_FORMAT_UNDEFINED);
        m_extent = std::exchange(other.m_extent, VkExtent2D{});
        m_mipLevelCount = std::exchange(other.m_mipLevelCount, kSingleLevelCount);
    }
    return *this;
}

void Image::destroy()
{
    if (m_device != VK_NULL_HANDLE) {
        if (m_imageView != VK_NULL_HANDLE) {
            vkDestroyImageView(m_device, m_imageView, nullptr);
        }
        if (m_image != VK_NULL_HANDLE) {
            vkDestroyImage(m_device, m_image, nullptr);
        }
    }
    m_memory = DeviceMemory();
    m_imageView = VK_NULL_HANDLE;
    m_image = VK_NULL_HANDLE;
    m_device = VK_NULL_HANDLE;
    m_format = VK_FORMAT_UNDEFINED;
    m_extent = VkExtent2D{};
    m_mipLevelCount = kSingleLevelCount;
}

Image Image::create(const ImageSettings& settings)
{
    if (settings.device == VK_NULL_HANDLE || settings.format == VK_FORMAT_UNDEFINED ||
        settings.extent.width == 0 || settings.extent.height == 0) {
        return Image();
    }

    Image result;
    result.m_device = settings.device;
    result.m_format = settings.format;
    result.m_extent = settings.extent;
    result.m_mipLevelCount = std::max(settings.mipLevelCount, kSingleLevelCount);
    result.m_image = createImageHandle(settings);
    if (result.m_image == VK_NULL_HANDLE) {
        return Image();
    }

    VkMemoryRequirements requirements{};
    vkGetImageMemoryRequirements(settings.device, result.m_image, &requirements);
    result.m_memory = DeviceMemory::allocate(
        DeviceMemorySettings{settings.physicalDevice, settings.device, requirements,
                             VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT});
    if (!result.m_memory.isValid() ||
        vkBindImageMemory(settings.device, result.m_image, result.m_memory.getHandle(),
                          kWholeMemoryOffset) != VK_SUCCESS) {
        return Image();
    }

    result.m_imageView = createImageViewHandle(settings, result.m_image);
    if (result.m_imageView == VK_NULL_HANDLE) {
        return Image();
    }
    return result;
}

bool Image::isValid() const
{
    return m_imageView != VK_NULL_HANDLE;
}

VkImage Image::getHandle() const
{
    return m_image;
}

VkImageView Image::getImageView() const
{
    return m_imageView;
}

VkFormat Image::getFormat() const
{
    return m_format;
}

VkExtent2D Image::getExtent() const
{
    return m_extent;
}

std::uint32_t Image::getMipLevelCount() const
{
    return m_mipLevelCount;
}

}
