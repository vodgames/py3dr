#pragma once

#include "MeshVertex.hpp"

#include <cstdint>
#include <vector>

namespace py3d::geometry {

struct MeshData {
    std::vector<MeshVertex> vertices;
    std::vector<std::uint32_t> indices;
};

}
