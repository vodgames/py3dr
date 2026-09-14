#include "WindowSystem.hpp"

#include <GLFW/glfw3.h>

#include <cstdint>
#include <utility>

namespace py3d::platform {

WindowSystem::WindowSystem(bool isInitialized)
    : m_isInitialized(isInitialized)
{
}

WindowSystem::~WindowSystem()
{
    destroy();
}

WindowSystem::WindowSystem(WindowSystem&& other) noexcept
    : m_isInitialized(std::exchange(other.m_isInitialized, false))
{
}

WindowSystem& WindowSystem::operator=(WindowSystem&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_isInitialized = std::exchange(other.m_isInitialized, false);
    }
    return *this;
}

void WindowSystem::destroy()
{
    if (m_isInitialized) {
        glfwTerminate();
        m_isInitialized = false;
    }
}

WindowSystem WindowSystem::create()
{
    return WindowSystem(glfwInit() == GLFW_TRUE);
}

bool WindowSystem::isValid() const
{
    return m_isInitialized;
}

bool WindowSystem::isVulkanSupported() const
{
    return glfwVulkanSupported() == GLFW_TRUE;
}

std::vector<const char*> WindowSystem::queryRequiredVulkanExtensions() const
{
    std::uint32_t extensionCount = 0;
    const char* const* extensionNames = glfwGetRequiredInstanceExtensions(&extensionCount);
    if (extensionNames == nullptr) {
        return {};
    }
    return std::vector<const char*>(extensionNames, extensionNames + extensionCount);
}

}
