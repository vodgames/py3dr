#pragma once

#include "rendering/drawing/MeshDrawRecorder.hpp"

#include <vulkan/vulkan.h>

#include <vector>

namespace py3d::rendering::shadow {

struct ShadowPassSettings {
    VkImage image = VK_NULL_HANDLE;
    VkImageView imageView = VK_NULL_HANDLE;
    VkExtent2D imageExtent{};
    drawing::MeshDrawSettings drawSettings;
};

std::vector<drawing::MeshDraw> projectDrawsFromLight(const std::vector<drawing::MeshDraw>& draws,
                                                     const math::Matrix4& lightViewProjection);

class ShadowPassRecorder {
public:
    explicit ShadowPassRecorder(const ShadowPassSettings& settings);

    void operator()(const drawing::FrameDrawContext& context) const;

private:
    ShadowPassSettings m_settings;
};

}
