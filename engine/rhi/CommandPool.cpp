#include "CommandPool.hpp"

#include <utility>

namespace py3d::rhi {
namespace {

VkCommandPool createCommandPool(VkDevice device, std::uint32_t queueFamilyIndex)
{
    VkCommandPoolCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    createInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    createInfo.queueFamilyIndex = queueFamilyIndex;

    VkCommandPool commandPool = VK_NULL_HANDLE;
    if (vkCreateCommandPool(device, &createInfo, nullptr, &commandPool) != VK_SUCCESS) {
        return VK_NULL_HANDLE;
    }
    return commandPool;
}

std::vector<VkCommandBuffer> allocateCommandBuffers(VkDevice device,
                                                    VkCommandPool commandPool,
                                                    std::uint32_t commandBufferCount)
{
    VkCommandBufferAllocateInfo allocateInfo{};
    allocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocateInfo.commandPool = commandPool;
    allocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocateInfo.commandBufferCount = commandBufferCount;

    std::vector<VkCommandBuffer> commandBuffers(commandBufferCount);
    if (vkAllocateCommandBuffers(device, &allocateInfo, commandBuffers.data()) != VK_SUCCESS) {
        return {};
    }
    return commandBuffers;
}

}

CommandPool::~CommandPool()
{
    destroy();
}

CommandPool::CommandPool(CommandPool&& other) noexcept
    : m_device(std::exchange(other.m_device, VK_NULL_HANDLE))
    , m_commandPool(std::exchange(other.m_commandPool, VK_NULL_HANDLE))
    , m_commandBuffers(std::move(other.m_commandBuffers))
{
    other.m_commandBuffers.clear();
}

CommandPool& CommandPool::operator=(CommandPool&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_device = std::exchange(other.m_device, VK_NULL_HANDLE);
        m_commandPool = std::exchange(other.m_commandPool, VK_NULL_HANDLE);
        m_commandBuffers = std::move(other.m_commandBuffers);
        other.m_commandBuffers.clear();
    }
    return *this;
}

void CommandPool::destroy()
{
    if (m_device != VK_NULL_HANDLE && m_commandPool != VK_NULL_HANDLE) {
        vkDestroyCommandPool(m_device, m_commandPool, nullptr);
    }
    m_commandBuffers.clear();
    m_commandPool = VK_NULL_HANDLE;
    m_device = VK_NULL_HANDLE;
}

CommandPool CommandPool::create(const CommandPoolSettings& settings)
{
    if (settings.device == VK_NULL_HANDLE || settings.commandBufferCount == 0) {
        return CommandPool();
    }

    const VkCommandPool commandPool = createCommandPool(settings.device, settings.queueFamilyIndex);
    if (commandPool == VK_NULL_HANDLE) {
        return CommandPool();
    }

    CommandPool result;
    result.m_device = settings.device;
    result.m_commandPool = commandPool;
    result.m_commandBuffers =
        allocateCommandBuffers(settings.device, commandPool, settings.commandBufferCount);
    if (result.m_commandBuffers.empty()) {
        return CommandPool();
    }
    return result;
}

bool CommandPool::isValid() const
{
    return m_commandPool != VK_NULL_HANDLE && !m_commandBuffers.empty();
}

VkCommandPool CommandPool::getHandle() const
{
    return m_commandPool;
}

VkCommandBuffer CommandPool::getCommandBuffer(std::uint32_t frameIndex) const
{
    if (frameIndex >= m_commandBuffers.size()) {
        return VK_NULL_HANDLE;
    }
    return m_commandBuffers[frameIndex];
}

}
