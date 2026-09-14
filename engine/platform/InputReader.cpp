#include "InputReader.hpp"

#include <GLFW/glfw3.h>

namespace py3d::platform {
namespace {

constexpr int kForwardKey = GLFW_KEY_W;
constexpr int kBackwardKey = GLFW_KEY_S;
constexpr int kLeftKey = GLFW_KEY_A;
constexpr int kRightKey = GLFW_KEY_D;
constexpr int kUpKey = GLFW_KEY_SPACE;
constexpr int kDownKey = GLFW_KEY_LEFT_CONTROL;
constexpr int kLookButton = GLFW_MOUSE_BUTTON_RIGHT;

bool isKeyPressed(GLFWwindow* window, int keyCode)
{
    return glfwGetKey(window, keyCode) == GLFW_PRESS;
}

InputState readPressedKeys(GLFWwindow* window)
{
    InputState state{};
    state.isForwardPressed = isKeyPressed(window, kForwardKey);
    state.isBackwardPressed = isKeyPressed(window, kBackwardKey);
    state.isLeftPressed = isKeyPressed(window, kLeftKey);
    state.isRightPressed = isKeyPressed(window, kRightKey);
    state.isUpPressed = isKeyPressed(window, kUpKey);
    state.isDownPressed = isKeyPressed(window, kDownKey);
    state.isLookActive = glfwGetMouseButton(window, kLookButton) == GLFW_PRESS;
    return state;
}

}

InputReader::InputReader(const Window& window)
    : m_window(&window)
{
}

InputState InputReader::readInputState()
{
    GLFWwindow* windowHandle = m_window->getHandle();
    if (windowHandle == nullptr) {
        return InputState{};
    }

    InputState state = readPressedKeys(windowHandle);

    double cursorXPixels = 0.0;
    double cursorYPixels = 0.0;
    glfwGetCursorPos(windowHandle, &cursorXPixels, &cursorYPixels);
    if (m_hasPreviousCursorPosition && state.isLookActive) {
        state.lookDeltaXPixels = static_cast<float>(cursorXPixels - m_previousCursorXPixels);
        state.lookDeltaYPixels = static_cast<float>(cursorYPixels - m_previousCursorYPixels);
    }

    m_previousCursorXPixels = cursorXPixels;
    m_previousCursorYPixels = cursorYPixels;
    m_hasPreviousCursorPosition = true;
    return state;
}

}
