#pragma once

#include "MeshData.hpp"
#include "math/Bounds.hpp"

namespace py3d::geometry {

math::Bounds computeMeshBounds(const MeshData& mesh);

}
