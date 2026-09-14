#include "DebugMessenger.hpp"

#include <iostream>
#include <utility>

namespace py3d::rhi {
namespace {

constexpr const char* kCreateMessengerFunctionName = "vkCreateDebugUtilsMessengerEXT";
constexpr const char* kDestroyMessengerFunctionName = "vkDestroyDebugUtilsMessengerEXT";
constexpr VkDebugUtilsMessageSeverityFlagsEXT kReportedSeverities =
    VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
constexpr VkDebugUtilsMessageTypeFlagsEXT kReportedTypes =
    VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
    VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;

// NOTE: signature imposed by VK_EXT_debug_utils, four parameters and two unused
VKAPI_ATTR VkBool32 VKAPI_CALL reportDebugMessage(
    VkDebugUtilsMessageSeverityFlagBitsEXT severity,
    VkDebugUtilsMessageTypeFlagsEXT,
    const VkDebugUtilsMessengerCallbackDataEXT* callbackData,
    void*)
{
    const bool isError = (severity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT) != 0;
    std::cerr << (isError ? "Vulkan error: " : "Vulkan warning: ")
              << callbackData->pMessage << '\n';
    return VK_FALSE;
}

VkDebugUtilsMessengerCreateInfoEXT buildMessengerCreateInfo()
{
    VkDebugUtilsMessengerCreateInfoEXT createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    createInfo.messageSeverity = kReportedSeverities;
    createInfo.messageType = kReportedTypes;
    createInfo.pfnUserCallback = reportDebugMessage;
    return createInfo;
}

}

DebugMessenger::DebugMessenger(VkInstance instance, VkDebugUtilsMessengerEXT messenger)
    : m_instance(instance)
    , m_messenger(messenger)
{
}

DebugMessenger::~DebugMessenger()
{
    destroy();
}

DebugMessenger::DebugMessenger(DebugMessenger&& other) noexcept
    : m_instance(std::exchange(other.m_instance, VK_NULL_HANDLE))
    , m_messenger(std::exchange(other.m_messenger, VK_NULL_HANDLE))
{
}

DebugMessenger& DebugMessenger::operator=(DebugMessenger&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_instance = std::exchange(other.m_instance, VK_NULL_HANDLE);
        m_messenger = std::exchange(other.m_messenger, VK_NULL_HANDLE);
    }
    return *this;
}

void DebugMessenger::destroy()
{
    if (m_instance != VK_NULL_HANDLE && m_messenger != VK_NULL_HANDLE) {
        const auto destroyMessenger = reinterpret_cast<PFN_vkDestroyDebugUtilsMessengerEXT>(
            vkGetInstanceProcAddr(m_instance, kDestroyMessengerFunctionName));
        if (destroyMessenger != nullptr) {
            destroyMessenger(m_instance, m_messenger, nullptr);
        }
    }
    m_instance = VK_NULL_HANDLE;
    m_messenger = VK_NULL_HANDLE;
}

DebugMessenger DebugMessenger::create(VkInstance instance)
{
    const auto createMessenger = reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(
        vkGetInstanceProcAddr(instance, kCreateMessengerFunctionName));
    if (createMessenger == nullptr) {
        return DebugMessenger();
    }

    const VkDebugUtilsMessengerCreateInfoEXT createInfo = buildMessengerCreateInfo();
    VkDebugUtilsMessengerEXT messenger = VK_NULL_HANDLE;
    if (createMessenger(instance, &createInfo, nullptr, &messenger) != VK_SUCCESS) {
        return DebugMessenger();
    }
    return DebugMessenger(instance, messenger);
}

bool DebugMessenger::isValid() const
{
    return m_messenger != VK_NULL_HANDLE;
}

}
