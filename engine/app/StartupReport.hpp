#pragma once

#include "rhi/device/PhysicalDeviceSelector.hpp"
#include "rhi/presentation/Swapchain.hpp"

#include <cstddef>
#include <string_view>
#include <vector>

namespace py3d::app {

void reportPhysicalDevices(const std::vector<rhi::device::PhysicalDeviceCandidate>& candidates);

void reportSelectedDevice(const rhi::device::PhysicalDeviceInfo& deviceInfo);

void reportScene(std::size_t meshCount, std::size_t materialCount, std::size_t objectCount);

void reportSwapchain(const rhi::presentation::Swapchain& swapchain);

void reportError(std::string_view message);

}
