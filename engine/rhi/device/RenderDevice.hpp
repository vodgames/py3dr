#pragma once

#include "QueueFamilies.hpp"

#include <vulkan/vulkan.h>

namespace py3d::rhi::device {

class RenderDevice {
public:
    static RenderDevice create(VkPhysicalDevice physicalDevice, const QueueFamilies& queueFamilies);

    RenderDevice() = default;
    ~RenderDevice();

    RenderDevice(const RenderDevice&) = delete;
    RenderDevice& operator=(const RenderDevice&) = delete;
    RenderDevice(RenderDevice&& other) noexcept;
    RenderDevice& operator=(RenderDevice&& other) noexcept;

    bool isValid() const;
    VkDevice getHandle() const;
    VkQueue getGraphicsQueue() const;
    VkQueue getTransferQueue() const;
    VkQueue getPresentQueue() const;

private:
    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    VkQueue m_graphicsQueue = VK_NULL_HANDLE;
    VkQueue m_transferQueue = VK_NULL_HANDLE;
    VkQueue m_presentQueue = VK_NULL_HANDLE;
};

}
