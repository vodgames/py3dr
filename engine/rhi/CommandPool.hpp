#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <vector>

namespace py3d::rhi {

struct CommandPoolSettings {
    VkDevice device = VK_NULL_HANDLE;
    std::uint32_t queueFamilyIndex = 0;
    std::uint32_t commandBufferCount = 0;
};

class CommandPool {
public:
    static CommandPool create(const CommandPoolSettings& settings);

    CommandPool() = default;
    ~CommandPool();

    CommandPool(const CommandPool&) = delete;
    CommandPool& operator=(const CommandPool&) = delete;
    CommandPool(CommandPool&& other) noexcept;
    CommandPool& operator=(CommandPool&& other) noexcept;

    bool isValid() const;
    VkCommandPool getHandle() const;
    VkCommandBuffer getCommandBuffer(std::uint32_t frameIndex) const;

private:
    void destroy();

    VkDevice m_device = VK_NULL_HANDLE;
    VkCommandPool m_commandPool = VK_NULL_HANDLE;
    std::vector<VkCommandBuffer> m_commandBuffers;
};

}
