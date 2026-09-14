#pragma once

namespace py3d::math {

struct Vector3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

Vector3 add(Vector3 first, Vector3 second);

Vector3 subtract(Vector3 first, Vector3 second);

Vector3 scale(Vector3 vector, float factor);

float computeDotProduct(Vector3 first, Vector3 second);

Vector3 computeCrossProduct(Vector3 first, Vector3 second);

float computeLength(Vector3 vector);

Vector3 normalize(Vector3 vector);

}
