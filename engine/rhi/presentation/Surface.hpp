#pragma once

#include <vulkan/vulkan.h>

namespace py3d::rhi::presentation {

class Surface {
public:
    Surface() = default;
    Surface(VkInstance instance, VkSurfaceKHR surface);
    ~Surface();

    Surface(const Surface&) = delete;
    Surface& operator=(const Surface&) = delete;
    Surface(Surface&& other) noexcept;
    Surface& operator=(Surface&& other) noexcept;

    bool isValid() const;
    VkSurfaceKHR getHandle() const;

private:
    void destroy();

    VkInstance m_instance = VK_NULL_HANDLE;
    VkSurfaceKHR m_surface = VK_NULL_HANDLE;
};

}
