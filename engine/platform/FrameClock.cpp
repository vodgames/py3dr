#include "FrameClock.hpp"

#include <GLFW/glfw3.h>

#include <algorithm>

namespace py3d::platform {
namespace {

constexpr double kMaximumDeltaSeconds = 0.1;

}

FrameClock::FrameClock()
    : m_previousTimeSeconds(glfwGetTime())
{
}

float FrameClock::measureDeltaSeconds()
{
    const double currentTimeSeconds = glfwGetTime();
    const double deltaSeconds =
        std::min(currentTimeSeconds - m_previousTimeSeconds, kMaximumDeltaSeconds);
    m_previousTimeSeconds = currentTimeSeconds;
    return static_cast<float>(std::max(deltaSeconds, 0.0));
}

}
