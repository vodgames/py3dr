#pragma once

#include "Vector3.hpp"

namespace py3d::math {

struct Bounds {
    Vector3 minimumCorner{};
    Vector3 maximumCorner{};
};

Bounds createEmptyBounds();

bool isEmptyBounds(const Bounds& bounds);

Bounds growToInclude(const Bounds& bounds, Vector3 point);

Vector3 computeBoundsCenter(const Bounds& bounds);

float computeBoundsRadius(const Bounds& bounds);

float computeFarthestCornerDistance(const Bounds& bounds, Vector3 scaleFactors);

}
