#pragma once

namespace py3d::platform {

class FrameClock {
public:
    FrameClock();

    float measureDeltaSeconds();

private:
    double m_previousTimeSeconds = 0.0;
};

}
