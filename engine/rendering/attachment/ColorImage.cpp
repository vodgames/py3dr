#include "ColorImage.hpp"

namespace py3d::rendering::attachment {
namespace {

constexpr std::uint32_t kSingleMipLevel = 1;

}

memory::Image createColorImage(const ColorImageSettings& settings)
{
    if (settings.sampleCount == VK_SAMPLE_COUNT_1_BIT) {
        return memory::Image();
    }

    return memory::Image::create(memory::ImageSettings{
        settings.physicalDevice, settings.device, settings.extent, settings.format,
        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, VK_IMAGE_ASPECT_COLOR_BIT, kSingleMipLevel,
        settings.sampleCount});
}

}
