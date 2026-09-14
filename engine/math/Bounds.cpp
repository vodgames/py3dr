#include "Bounds.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace py3d::math {
namespace {

constexpr float kHalf = 0.5f;

float selectFarthestComponent(float minimumComponent, float maximumComponent, float scaleFactor)
{
    return std::max(std::abs(minimumComponent), std::abs(maximumComponent)) *
           std::abs(scaleFactor);
}

}

Bounds createEmptyBounds()
{
    const float largest = std::numeric_limits<float>::max();
    return Bounds{Vector3{largest, largest, largest}, Vector3{-largest, -largest, -largest}};
}

bool isEmptyBounds(const Bounds& bounds)
{
    return bounds.minimumCorner.x > bounds.maximumCorner.x ||
           bounds.minimumCorner.y > bounds.maximumCorner.y ||
           bounds.minimumCorner.z > bounds.maximumCorner.z;
}

Bounds growToInclude(const Bounds& bounds, Vector3 point)
{
    return Bounds{Vector3{std::min(bounds.minimumCorner.x, point.x),
                          std::min(bounds.minimumCorner.y, point.y),
                          std::min(bounds.minimumCorner.z, point.z)},
                  Vector3{std::max(bounds.maximumCorner.x, point.x),
                          std::max(bounds.maximumCorner.y, point.y),
                          std::max(bounds.maximumCorner.z, point.z)}};
}

Vector3 computeBoundsCenter(const Bounds& bounds)
{
    if (isEmptyBounds(bounds)) {
        return Vector3{};
    }
    return scale(add(bounds.minimumCorner, bounds.maximumCorner), kHalf);
}

float computeBoundsRadius(const Bounds& bounds)
{
    if (isEmptyBounds(bounds)) {
        return 0.0f;
    }
    return computeLength(subtract(bounds.maximumCorner, bounds.minimumCorner)) * kHalf;
}

float computeFarthestCornerDistance(const Bounds& bounds, Vector3 scaleFactors)
{
    if (isEmptyBounds(bounds)) {
        return 0.0f;
    }
    return computeLength(Vector3{
        selectFarthestComponent(bounds.minimumCorner.x, bounds.maximumCorner.x, scaleFactors.x),
        selectFarthestComponent(bounds.minimumCorner.y, bounds.maximumCorner.y, scaleFactors.y),
        selectFarthestComponent(bounds.minimumCorner.z, bounds.maximumCorner.z, scaleFactors.z)});
}

}
