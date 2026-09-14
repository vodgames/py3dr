#pragma once

#include "math/Vector2.hpp"
#include "math/Vector3.hpp"
#include "pipeline/VertexLayout.hpp"

namespace py3d::geometry {

struct MeshVertex {
    math::Vector3 positionModel{};
    math::Vector3 normalModel{};
    math::Vector2 textureCoordinate{};
};

pipeline::VertexLayout describeMeshVertexLayout();

}
