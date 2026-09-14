#include "Vector3.hpp"

#include <cmath>

namespace py3d::math {
namespace {

constexpr float kMinimumLength = 1e-6f;

}

Vector3 add(Vector3 first, Vector3 second)
{
    return Vector3{first.x + second.x, first.y + second.y, first.z + second.z};
}

Vector3 subtract(Vector3 first, Vector3 second)
{
    return Vector3{first.x - second.x, first.y - second.y, first.z - second.z};
}

Vector3 scale(Vector3 vector, float factor)
{
    return Vector3{vector.x * factor, vector.y * factor, vector.z * factor};
}

float computeDotProduct(Vector3 first, Vector3 second)
{
    return first.x * second.x + first.y * second.y + first.z * second.z;
}

Vector3 computeCrossProduct(Vector3 first, Vector3 second)
{
    return Vector3{first.y * second.z - first.z * second.y,
                   first.z * second.x - first.x * second.z,
                   first.x * second.y - first.y * second.x};
}

float computeLength(Vector3 vector)
{
    return std::sqrt(computeDotProduct(vector, vector));
}

Vector3 normalize(Vector3 vector)
{
    const float length = computeLength(vector);
    if (length < kMinimumLength) {
        return Vector3{};
    }
    return scale(vector, 1.0f / length);
}

}
