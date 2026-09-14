#pragma once

#include "Vector3.hpp"

#include <array>
#include <cstddef>

namespace py3d::math {

struct Matrix4 {
    std::array<float, 16> values{};
};

struct PerspectiveProjectionSettings {
    float verticalFieldOfViewRadians = 0.0f;
    float aspectRatio = 1.0f;
    float nearPlaneDistance = 0.1f;
    float farPlaneDistance = 100.0f;
};

float readElement(const Matrix4& matrix, std::size_t rowIndex, std::size_t columnIndex);

Matrix4 createIdentity();

Matrix4 createTranslation(Vector3 translation);

Matrix4 createScale(Vector3 factors);

Matrix4 createRotationX(float angleRadians);

Matrix4 createRotationY(float angleRadians);

Matrix4 createRotationZ(float angleRadians);

Matrix4 createPerspectiveProjection(const PerspectiveProjectionSettings& settings);

Matrix4 createLookAtView(Vector3 eyeWorld, Vector3 targetWorld, Vector3 upWorld);

Matrix4 multiply(const Matrix4& left, const Matrix4& right);

Vector3 transformPoint(const Matrix4& transform, Vector3 point);

}
