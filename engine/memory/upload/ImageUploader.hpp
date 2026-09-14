#pragma once

#include "memory/Image.hpp"

#include <vulkan/vulkan.h>

namespace py3d::memory::upload {

struct ImageUploadSettings {
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE;
    VkCommandPool commandPool = VK_NULL_HANDLE;
};

struct ImageUploadRequest {
    const void* pixels = nullptr;
    VkDeviceSize sizeBytes = 0;
    VkExtent2D extent{};
    VkFormat format = VK_FORMAT_UNDEFINED;
};

class ImageUploader {
public:
    explicit ImageUploader(const ImageUploadSettings& settings);

    VkPhysicalDevice getPhysicalDevice() const;
    VkDevice getDevice() const;
    Image createSampledImage(const ImageUploadRequest& request) const;

private:
    bool copyIntoImage(VkBuffer source, const Image& destination) const;

    ImageUploadSettings m_settings;
};

}
