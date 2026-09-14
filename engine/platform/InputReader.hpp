#pragma once

#include "InputState.hpp"
#include "Window.hpp"

namespace py3d::platform {

class InputReader {
public:
    explicit InputReader(const Window& window);

    InputState readInputState();

private:
    const Window* m_window = nullptr;
    double m_previousCursorXPixels = 0.0;
    double m_previousCursorYPixels = 0.0;
    bool m_hasPreviousCursorPosition = false;
};

}
