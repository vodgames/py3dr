#pragma once

#include "rhi/presentation/Surface.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <string>

struct GLFWwindow;

namespace py3d::platform {

struct WindowSettings {
    std::uint32_t widthPixels = 0;
    std::uint32_t heightPixels = 0;
    std::string title;
};

class Window {
public:
    static Window create(const WindowSettings& settings);
    static void pollEvents();
    static void waitEvents();

    Window() = default;
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&& other) noexcept;
    Window& operator=(Window&& other) noexcept;

    bool isValid() const;
    bool shouldClose() const;
    VkExtent2D queryFramebufferExtent() const;
    rhi::presentation::Surface createSurface(VkInstance instance) const;
    GLFWwindow* getHandle() const;

private:
    explicit Window(GLFWwindow* handle);

    void destroy();

    GLFWwindow* m_window = nullptr;
};

}
