#pragma once

#include <vector>

namespace py3d::platform {

class WindowSystem {
public:
    static WindowSystem create();

    WindowSystem() = default;
    ~WindowSystem();

    WindowSystem(const WindowSystem&) = delete;
    WindowSystem& operator=(const WindowSystem&) = delete;
    WindowSystem(WindowSystem&& other) noexcept;
    WindowSystem& operator=(WindowSystem&& other) noexcept;

    bool isValid() const;
    bool isVulkanSupported() const;
    std::vector<const char*> queryRequiredVulkanExtensions() const;

private:
    explicit WindowSystem(bool isInitialized);

    void destroy();

    bool m_isInitialized = false;
};

}
