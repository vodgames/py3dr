#include "DeviceSetup.hpp"

#include "StartupReport.hpp"
#include "rendering/attachment/DepthImage.hpp"
#include "rendering/attachment/Multisampling.hpp"
#include "rhi/presentation/SwapchainSupport.hpp"

namespace py3d::app {
namespace {

constexpr VkSampleCountFlagBits kRequestedSampleCount = VK_SAMPLE_COUNT_4_BIT;

std::optional<rhi::device::PhysicalDeviceCandidate> selectPhysicalDevice(
    const EngineContext& context)
{
    const std::vector<rhi::device::PhysicalDeviceCandidate> candidates =
        rhi::device::queryPhysicalDevices(context.instance, context.surface);
    reportPhysicalDevices(candidates);

    const std::optional<rhi::device::PhysicalDeviceCandidate> bestCandidate =
        rhi::device::selectBestPhysicalDevice(candidates, rhi::device::scorePhysicalDevice);
    if (!bestCandidate.has_value()) {
        reportError("No suitable Vulkan device found");
        return std::nullopt;
    }
    reportSelectedDevice(bestCandidate->info);
    return bestCandidate;
}

std::optional<DeviceSelection> describeAttachmentFormats(const EngineContext& context,
                                                         VkPhysicalDevice physicalDevice)
{
    const rhi::presentation::SwapchainSupportDetails support =
        rhi::presentation::querySwapchainSupport(physicalDevice, context.surface);
    const std::optional<VkSurfaceFormatKHR> surfaceFormat =
        rhi::presentation::chooseSurfaceFormat(support.formats);
    const VkFormat depthFormat = rendering::attachment::selectDepthFormat(
        physicalDevice, VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT);
    if (!surfaceFormat.has_value() || depthFormat == VK_FORMAT_UNDEFINED) {
        reportError("The selected device exposes no usable colour or depth format");
        return std::nullopt;
    }

    DeviceSelection selection{};
    selection.physicalDevice = physicalDevice;
    selection.queueFamilies = rhi::device::findQueueFamilies(physicalDevice, context.surface);
    selection.colorAttachmentFormat = surfaceFormat->format;
    selection.depthAttachmentFormat = depthFormat;
    selection.sampleCount = rendering::attachment::selectSampleCount(
        rendering::attachment::queryColorAndDepthSampleCounts(physicalDevice),
        kRequestedSampleCount);
    return selection;
}

}

std::optional<DeviceSelection> selectDevice(const EngineContext& context)
{
    const std::optional<rhi::device::PhysicalDeviceCandidate> candidate =
        selectPhysicalDevice(context);
    if (!candidate.has_value()) {
        return std::nullopt;
    }
    return describeAttachmentFormats(context, candidate->handle);
}

DeviceSelection withRenderDevice(const DeviceSelection& selection,
                                 const rhi::device::RenderDevice& renderDevice)
{
    DeviceSelection completedSelection = selection;
    completedSelection.device = renderDevice.getHandle();
    completedSelection.graphicsQueue = renderDevice.getGraphicsQueue();
    completedSelection.transferQueue = renderDevice.getTransferQueue();
    completedSelection.presentQueue = renderDevice.getPresentQueue();
    return completedSelection;
}

}
