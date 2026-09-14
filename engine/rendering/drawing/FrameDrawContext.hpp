#pragma once

#include <vulkan/vulkan.h>

#include <cstdint>
#include <functional>

namespace py3d::rendering::drawing {

struct FrameDrawContext {
    VkCommandBuffer commandBuffer = VK_NULL_HANDLE;
    VkExtent2D imageExtent{};
    std::uint32_t frameIndex = 0;
};

using FrameCommandRecorder = std::function<void(const FrameDrawContext&)>;

struct FrameRecorders {
    FrameCommandRecorder recordOffscreenCommands;
    FrameCommandRecorder recordDrawCommands;
};

}
