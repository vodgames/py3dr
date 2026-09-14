#include "Window.hpp"

#include <GLFW/glfw3.h>

#include <utility>

namespace py3d::platform {

Window::Window(GLFWwindow* handle)
    : m_window(handle)
{
}

Window::~Window()
{
    destroy();
}

Window::Window(Window&& other) noexcept
    : m_window(std::exchange(other.m_window, nullptr))
{
}

Window& Window::operator=(Window&& other) noexcept
{
    if (this != &other) {
        destroy();
        m_window = std::exchange(other.m_window, nullptr);
    }
    return *this;
}

void Window::destroy()
{
    if (m_window != nullptr) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }
}

Window Window::create(const WindowSettings& settings)
{
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    GLFWwindow* handle = glfwCreateWindow(static_cast<int>(settings.widthPixels),
                                          static_cast<int>(settings.heightPixels),
                                          settings.title.c_str(), nullptr, nullptr);
    return Window(handle);
}

void Window::waitEvents()
{
    glfwWaitEvents();
}

void Window::pollEvents()
{
    glfwPollEvents();
}

bool Window::isValid() const
{
    return m_window != nullptr;
}

bool Window::shouldClose() const
{
    return glfwWindowShouldClose(m_window) == GLFW_TRUE;
}

VkExtent2D Window::queryFramebufferExtent() const
{
    int widthPixels = 0;
    int heightPixels = 0;
    glfwGetFramebufferSize(m_window, &widthPixels, &heightPixels);
    return VkExtent2D{static_cast<std::uint32_t>(widthPixels),
                      static_cast<std::uint32_t>(heightPixels)};
}

GLFWwindow* Window::getHandle() const
{
    return m_window;
}

rhi::presentation::Surface Window::createSurface(VkInstance instance) const
{
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    if (glfwCreateWindowSurface(instance, m_window, nullptr, &surface) != VK_SUCCESS) {
        return rhi::presentation::Surface();
    }
    return rhi::presentation::Surface(instance, surface);
}

}
