#include "Matrix4.hpp"

#include <cmath>

namespace py3d::math {
namespace {

constexpr std::size_t kRowCount = 4;
constexpr std::size_t kColumnCount = 4;
constexpr std::size_t kAxisCount = 3;
constexpr float kMinimumHomogeneousWeight = 1e-6f;
constexpr float kHalf = 0.5f;

struct ElementPosition {
    std::size_t rowIndex = 0;
    std::size_t columnIndex = 0;
};

std::size_t computeIndex(std::size_t rowIndex, std::size_t columnIndex)
{
    return columnIndex * kRowCount + rowIndex;
}

float computeProductElement(const Matrix4& left, const Matrix4& right, ElementPosition position)
{
    float sum = 0.0f;
    for (std::size_t stepIndex = 0; stepIndex < kColumnCount; ++stepIndex) {
        sum += readElement(left, position.rowIndex, stepIndex) *
               readElement(right, stepIndex, position.columnIndex);
    }
    return sum;
}

float transformComponent(const Matrix4& transform, std::size_t rowIndex, Vector3 point)
{
    return readElement(transform, rowIndex, 0) * point.x +
           readElement(transform, rowIndex, 1) * point.y +
           readElement(transform, rowIndex, 2) * point.z +
           readElement(transform, rowIndex, 3);
}

}

float readElement(const Matrix4& matrix, std::size_t rowIndex, std::size_t columnIndex)
{
    return matrix.values[computeIndex(rowIndex, columnIndex)];
}

Matrix4 createIdentity()
{
    Matrix4 result{};
    for (std::size_t diagonalIndex = 0; diagonalIndex < kRowCount; ++diagonalIndex) {
        result.values[computeIndex(diagonalIndex, diagonalIndex)] = 1.0f;
    }
    return result;
}

Matrix4 createTranslation(Vector3 translation)
{
    Matrix4 result = createIdentity();
    result.values[computeIndex(0, 3)] = translation.x;
    result.values[computeIndex(1, 3)] = translation.y;
    result.values[computeIndex(2, 3)] = translation.z;
    return result;
}

Matrix4 createScale(Vector3 factors)
{
    Matrix4 result = createIdentity();
    result.values[computeIndex(0, 0)] = factors.x;
    result.values[computeIndex(1, 1)] = factors.y;
    result.values[computeIndex(2, 2)] = factors.z;
    return result;
}

Matrix4 createRotationX(float angleRadians)
{
    const float cosine = std::cos(angleRadians);
    const float sine = std::sin(angleRadians);

    Matrix4 result = createIdentity();
    result.values[computeIndex(1, 1)] = cosine;
    result.values[computeIndex(1, 2)] = -sine;
    result.values[computeIndex(2, 1)] = sine;
    result.values[computeIndex(2, 2)] = cosine;
    return result;
}

Matrix4 createRotationY(float angleRadians)
{
    const float cosine = std::cos(angleRadians);
    const float sine = std::sin(angleRadians);

    Matrix4 result = createIdentity();
    result.values[computeIndex(0, 0)] = cosine;
    result.values[computeIndex(0, 2)] = sine;
    result.values[computeIndex(2, 0)] = -sine;
    result.values[computeIndex(2, 2)] = cosine;
    return result;
}

Matrix4 createRotationZ(float angleRadians)
{
    const float cosine = std::cos(angleRadians);
    const float sine = std::sin(angleRadians);

    Matrix4 result = createIdentity();
    result.values[computeIndex(0, 0)] = cosine;
    result.values[computeIndex(0, 1)] = -sine;
    result.values[computeIndex(1, 0)] = sine;
    result.values[computeIndex(1, 1)] = cosine;
    return result;
}

Matrix4 createPerspectiveProjection(const PerspectiveProjectionSettings& settings)
{
    const float focalLength = 1.0f / std::tan(settings.verticalFieldOfViewRadians * kHalf);
    const float depthRange = settings.nearPlaneDistance - settings.farPlaneDistance;

    Matrix4 result{};
    result.values[computeIndex(0, 0)] = focalLength / settings.aspectRatio;
    result.values[computeIndex(1, 1)] = -focalLength;
    result.values[computeIndex(2, 2)] = settings.farPlaneDistance / depthRange;
    result.values[computeIndex(3, 2)] = -1.0f;
    result.values[computeIndex(2, 3)] =
        settings.nearPlaneDistance * settings.farPlaneDistance / depthRange;
    return result;
}

Matrix4 createLookAtView(Vector3 eyeWorld, Vector3 targetWorld, Vector3 upWorld)
{
    const Vector3 forward = normalize(subtract(targetWorld, eyeWorld));
    const Vector3 right = normalize(computeCrossProduct(forward, upWorld));
    const Vector3 trueUp = computeCrossProduct(right, forward);

    const std::array<Vector3, kAxisCount> basis{right, trueUp, scale(forward, -1.0f)};
    const std::array<float, kAxisCount> translations{-computeDotProduct(right, eyeWorld),
                                                     -computeDotProduct(trueUp, eyeWorld),
                                                     computeDotProduct(forward, eyeWorld)};

    Matrix4 result = createIdentity();
    for (std::size_t rowIndex = 0; rowIndex < kAxisCount; ++rowIndex) {
        const Vector3 axis = basis[rowIndex];
        result.values[computeIndex(rowIndex, 0)] = axis.x;
        result.values[computeIndex(rowIndex, 1)] = axis.y;
        result.values[computeIndex(rowIndex, 2)] = axis.z;
        result.values[computeIndex(rowIndex, 3)] = translations[rowIndex];
    }
    return result;
}

Matrix4 multiply(const Matrix4& left, const Matrix4& right)
{
    Matrix4 result{};
    for (std::size_t columnIndex = 0; columnIndex < kColumnCount; ++columnIndex) {
        for (std::size_t rowIndex = 0; rowIndex < kRowCount; ++rowIndex) {
            result.values[computeIndex(rowIndex, columnIndex)] =
                computeProductElement(left, right, ElementPosition{rowIndex, columnIndex});
        }
    }
    return result;
}

Vector3 transformPoint(const Matrix4& transform, Vector3 point)
{
    const Vector3 transformed{transformComponent(transform, 0, point),
                              transformComponent(transform, 1, point),
                              transformComponent(transform, 2, point)};
    const float homogeneousWeight = transformComponent(transform, 3, point);
    if (std::abs(homogeneousWeight) < kMinimumHomogeneousWeight) {
        return transformed;
    }
    return scale(transformed, 1.0f / homogeneousWeight);
}

}
