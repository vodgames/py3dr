#pragma once

#include "math/Vector3.hpp"

namespace py3d::material {

struct MaterialUniforms {
    math::Vector3 surfaceColor{};
    float specularPower = 0.0f;
};

static_assert(sizeof(MaterialUniforms) == 16,
              "MaterialUniforms must match the std140 layout of the shader block");

}
