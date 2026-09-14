#include "VulkanInstance.hpp"

#include <cstdint>
#include <iostream>
#include <string_view>
#include <utility>

namespace py3d::rhi {
namespace {

constexpr const char* kApplicationName = "py3d";
constexpr std::uint32_t kApplicationVersion = VK_MAKE_API_VERSION(0, 0, 1, 0);
constexpr std::uint32_t kVulkanApiVersion = VK_API_VERSION_1_3;
constexpr const char* kValidationLayerName = "VK_LAYER_KHRONOS_validation";

bool isValidationLayerAvailable()
{
    std::uint32_t layerCount = 0;
    vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

    std::vector<VkLayerProperties> availableLayers(layerCount);
    vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

    for (const VkLayerProperties& layer : availableLayers) {
        if (std::string_view(layer.layerName) == kValidationLayerName) {
            return true;
        }
    }
    return false;
}

std::vector<const char*> selectValidationLayers()
{
#ifdef PY3D_ENABLE_VALIDATION_LAYERS
    if (isValidationLayerAvailable()) {
        return {kValidationLayerName};
    }
    std::cerr << "Validation layers requested but not available\n";
#endif
    return {};
}

std::vector<const char*> buildInstanceExtensions(const std::vector<const char*>& requiredExtensions,
                                                 bool hasValidationLayers)
{
    std::vector<const char*> extensions = requiredExtensions;
    if (hasValidationLayers) {
        extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    }
    return extensions;
}

}

VulkanInstance::VulkanInstance(VkInstance instance, bool hasValidationLayers)
    : m_instance(instance)
    , m_hasValidationLayers(hasValidationLayers)
{
}

VulkanInstance::~VulkanInstance()
{
    if (m_instance != VK_NULL_HANDLE) {
        vkDestroyInstance(m_instance, nullptr);
    }
}

VulkanInstance::VulkanInstance(VulkanInstance&& other) noexcept
    : m_instance(std::exchange(other.m_instance, VK_NULL_HANDLE))
    , m_hasValidationLayers(std::exchange(other.m_hasValidationLayers, false))
{
}

VulkanInstance& VulkanInstance::operator=(VulkanInstance&& other) noexcept
{
    if (this != &other) {
        if (m_instance != VK_NULL_HANDLE) {
            vkDestroyInstance(m_instance, nullptr);
        }
        m_instance = std::exchange(other.m_instance, VK_NULL_HANDLE);
        m_hasValidationLayers = std::exchange(other.m_hasValidationLayers, false);
    }
    return *this;
}

VulkanInstance VulkanInstance::create(const std::vector<const char*>& requiredExtensions)
{
    VkApplicationInfo applicationInfo{};
    applicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    applicationInfo.pApplicationName = kApplicationName;
    applicationInfo.applicationVersion = kApplicationVersion;
    applicationInfo.pEngineName = kApplicationName;
    applicationInfo.engineVersion = kApplicationVersion;
    applicationInfo.apiVersion = kVulkanApiVersion;

    const std::vector<const char*> requiredLayers = selectValidationLayers();
    const bool hasValidationLayers = !requiredLayers.empty();
    const std::vector<const char*> enabledExtensions =
        buildInstanceExtensions(requiredExtensions, hasValidationLayers);

    VkInstanceCreateInfo instanceInfo{};
    instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instanceInfo.pApplicationInfo = &applicationInfo;
    instanceInfo.enabledExtensionCount = static_cast<std::uint32_t>(enabledExtensions.size());
    instanceInfo.ppEnabledExtensionNames = enabledExtensions.data();
    instanceInfo.enabledLayerCount = static_cast<std::uint32_t>(requiredLayers.size());
    instanceInfo.ppEnabledLayerNames = requiredLayers.data();

    VkInstance instance = VK_NULL_HANDLE;
    if (vkCreateInstance(&instanceInfo, nullptr, &instance) != VK_SUCCESS) {
        return VulkanInstance();
    }
    return VulkanInstance(instance, hasValidationLayers);
}

bool VulkanInstance::isValid() const
{
    return m_instance != VK_NULL_HANDLE;
}

bool VulkanInstance::hasValidationLayers() const
{
    return m_hasValidationLayers;
}

VkInstance VulkanInstance::getHandle() const
{
    return m_instance;
}

}
