#pragma once

#include <vulkan/vulkan.h>

namespace py3d::rhi {

class DebugMessenger {
public:
    static DebugMessenger create(VkInstance instance);

    DebugMessenger() = default;
    ~DebugMessenger();

    DebugMessenger(const DebugMessenger&) = delete;
    DebugMessenger& operator=(const DebugMessenger&) = delete;
    DebugMessenger(DebugMessenger&& other) noexcept;
    DebugMessenger& operator=(DebugMessenger&& other) noexcept;

    bool isValid() const;

private:
    DebugMessenger(VkInstance instance, VkDebugUtilsMessengerEXT messenger);

    void destroy();

    VkInstance m_instance = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT m_messenger = VK_NULL_HANDLE;
};

}
