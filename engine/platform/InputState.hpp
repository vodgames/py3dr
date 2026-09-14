#pragma once

namespace py3d::platform {

struct InputState {
    bool isForwardPressed = false;
    bool isBackwardPressed = false;
    bool isLeftPressed = false;
    bool isRightPressed = false;
    bool isUpPressed = false;
    bool isDownPressed = false;
    bool isLookActive = false;
    float lookDeltaXPixels = 0.0f;
    float lookDeltaYPixels = 0.0f;
};

}
