#include "Swapchain.hpp"

#include "SwapchainSupport.hpp"

#include <array>
#include <optional>
#include <utility>

namespace py3d::rhi::presentation {
namespace {

constexpr std::uint32_t kImageArrayLayerCount = 1;
constexpr std::uint32_t kMipLevelCount = 1;

struct SwapchainCreationPlan {
    VkSurfaceFormatKHR surfaceFormat{};
    VkPresentModeKHR presentMode = VK_PRESENT_MODE_FIFO_KHR;
    VkExtent2D imageExtent{};
    std::uint32_t imageCount = 0;
    VkSurfaceTransformFlagBitsKHR surfaceTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
};

std::optional<SwapchainCreationPlan> planSwapchainCreation(const SwapchainSupportDetails& support,
                                                           VkExtent2D framebufferExtent)
{
    const std::optional<VkSurfaceFormatKHR> surfaceFormat = chooseSurfaceFormat(support.formats);
    if (!surfaceFormat.has_value() || support.presentModes.empty()) {
        return std::nullopt;
    }

    const VkExtent2D imageExtent = chooseImageExtent(support.capabilities, framebufferExtent);
    if (imageExtent.width == 0 || imageExtent.height == 0) {
        return std::nullopt;
    }

    SwapchainCreationPlan plan{};
    plan.surfaceFormat = surfaceFormat.value();
    plan.presentMode = choosePresentMode(support.presentModes);
    plan.imageExtent = imageExtent;
    plan.imageCount = chooseImageCount(support.capabilities);
    plan.surfaceTransform = support.capabilities.currentTransform;
    return plan;
}

VkSwapchainCreateInfoKHR buildSwapchainCreateInfo(VkSurfaceKHR surface,
                                                  VkSwapchainKHR oldSwapchain,
                                                  const SwapchainCreationPlan& plan)
{
    VkSwapchainCreateInfoKHR createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface = surface;
    createInfo.minImageCount = plan.imageCount;
    createInfo.imageFormat = plan.surfaceFormat.format;
    createInfo.imageColorSpace = plan.surfaceFormat.colorSpace;
    createInfo.imageExtent = plan.imageExtent;
    createInfo.imageArrayLayers = kImageArrayLayerCount;
    createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    createInfo.preTransform = plan.surfaceTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode = plan.presentMode;
    createInfo.clipped = VK_TRUE;
    createInfo.oldSwapchain = oldSwapchain;
    return createInfo;
}

std::vector<VkImage> querySwapchainImages(VkDevice device, VkSwapchainKHR swapchain)
{
    std::uint32_t imageCount = 0;
    vkGetSwapchainImagesKHR(device, swapchain, &imageCount, nullptr);

    std::vector<VkImage> images(imageCount);
    vkGetSwapchainImagesKHR(device, swapchain, &imageCount, images.data());
    return images;
}

VkImageViewCreateInfo buildImageViewCreateInfo(VkImage image, VkFormat imageFormat)
{
    VkImageViewCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    createInfo.image = image;
    createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    createInfo.format = imageFormat;
    createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    createInfo.subresourceRange.baseMipLevel = 0;
    createInfo.subresourceRange.levelCount = kMipLevelCount;
    createInfo.subresourceRange.baseArrayLayer = 0;
    createInfo.subresourceRange.layerCount = kImageArrayLayerCount;
    return createInfo;
}

std::vector<VkImageView> createImageViews(VkDevice device,
                                          const std::vector<VkImage>& images,
                                          VkFormat imageFormat)
{
    std::vector<VkImageView> imageViews;
    imageViews.reserve(images.size());

    for (VkImage image : images) {
        const VkImageViewCreateInfo createInfo = buildImageViewCreateInfo(image, imageFormat);
        VkImageView imageView = VK_NULL_HANDLE;
        if (vkCreateImageView(device, &createInfo, nullptr, &imageView) != VK_SUCCESS) {
            for (VkImageView createdView : imageViews) {
                vkDestroyImageView(device, createdView, nullptr);
            }
            return {};
        }
        imageViews.push_back(imageView);
    }
    return imageViews;
}

}

Swapchain Swapchain::create(const SwapchainSettings& settings)
{
    if (!settings.queueFamilies.graphicsFamily.has_value() ||
        !settings.queueFamilies.presentFamily.has_value()) {
        return Swapchain();
    }

    const SwapchainSupportDetails support =
        querySwapchainSupport(settings.physicalDevice, settings.surface);
    const std::optional<SwapchainCreationPlan> plan =
        planSwapchainCreation(support, settings.framebufferExtent);
    if (!plan.has_value()) {
        return Swapchain();
    }

    VkSwapchainCreateInfoKHR createInfo =
        buildSwapchainCreateInfo(settings.surface, settings.oldSwapchain, plan.value());

    const std::array<std::uint32_t, 2> sharedFamilyIndices{
        settings.queueFamilies.graphicsFamily.value(),
        settings.queueFamilies.presentFamily.value()};
    if (sharedFamilyIndices[0] != sharedFamilyIndices[1]) {
        createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        createInfo.queueFamilyIndexCount = static_cast<std::uint32_t>(sharedFamilyIndices.size());
        createInfo.pQueueFamilyIndices = sharedFamilyIndices.data();
    }

    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    if (vkCreateSwapchainKHR(settings.device, &createInfo, nullptr, &swapchain) != VK_SUCCESS) {
        return Swapchain();
    }

    Swapchain result;
    result.m_device = settings.device;
    result.m_swapchain = swapchain;
    result.m_imageFormat = plan->surfaceFormat.format;
    result.m_imageExtent = plan->imageExtent;
    result.m_images = querySwapchainImages(settings.device, swapchain);
    result.m_imageViews = createImageViews(settings.device, result.m_images, result.m_imageFormat);
    if (result.m_imageViews.empty()) {
        return Swapchain();
    }
    return result;
}

Swapchain::~Swapchain()
{
    destroy();
}

Swapchain::Swapchain(Swapchain&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_swapchain(std::exchange(other.m_swapchain, VK_NULL_HANDLE))
    , m_imageFormat(std::exchange(other.m_imageFormat, VK_FORMAT_UNDEFINED))
    , m_imageExtent(std::exchange(other.m_imageExtent, VkExtent2D{}))
    , m_images(std::move(other.m_images))
    , m_imageViews(std::move(other.m_imageViews))
{
    other.m_images.clear();
    other.m_imageViews.clear();
}

Swapchain& Swapchain::operator=(Swapchain&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_swapchain = std::exchange(other.m_swapchain, VK_NULL_HANDLE);
        m_imageFormat = std::exchange(other.m_imageFormat, VK_FORMAT_UNDEFINED);
        m_imageExtent = std::exchange(other.m_imageExtent, VkExtent2D{});
        m_images = std::move(other.m_images);
        m_imageViews = std::move(other.m_imageViews);
        other.m_images.clear();
        other.m_imageViews.clear();
    }
    return *this;
}

void Swapchain::destroy()
{
    if (m_device != VK_NULL_HANDLE) {
        for (VkImageView imageView : m_imageViews) {
            vkDestroyImageView(m_device, imageView, nullptr);
        }
        if (m_swapchain != VK_NULL_HANDLE) {
            vkDestroySwapchainKHR(m_device, m_swapchain, nullptr);
        }
    }
    m_imageViews.clear();
    m_images.clear();
    m_swapchain = VK_NULL_HANDLE;
    m_device = VK_NULL_HANDLE;
    m_imageFormat = VK_FORMAT_UNDEFINED;
    m_imageExtent = VkExtent2D{};
}

bool Swapchain::isValid() const
{
    return m_swapchain != VK_NULL_HANDLE;
}

VkSwapchainKHR Swapchain::getHandle() const
{
    return m_swapchain;
}

VkFormat Swapchain::getImageFormat() const
{
    return m_imageFormat;
}

VkExtent2D Swapchain::getImageExtent() const
{
    return m_imageExtent;
}

std::uint32_t Swapchain::getImageCount() const
{
    return static_cast<std::uint32_t>(m_images.size());
}

const std::vector<VkImage>& Swapchain::getImages() const
{
    return m_images;
}

const std::vector<VkImageView>& Swapchain::getImageViews() const
{
    return m_imageViews;
}

}
