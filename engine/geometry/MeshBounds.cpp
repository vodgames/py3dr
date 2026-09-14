#include "MeshBounds.hpp"

namespace py3d::geometry {

math::Bounds computeMeshBounds(const MeshData& mesh)
{
    math::Bounds bounds = math::createEmptyBounds();
    for (const MeshVertex& vertex : mesh.vertices) {
        bounds = math::growToInclude(bounds, vertex.positionModel);
    }
    return bounds;
}

}
