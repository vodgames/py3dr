#include "MeshVertex.hpp"

namespace py3d::geometry {
namespace {

constexpr std::uint32_t kPositionLocation = 0;
constexpr std::uint32_t kNormalLocation = 1;
constexpr std::uint32_t kTextureCoordinateLocation = 2;
constexpr VkFormat kVector3Format = VK_FORMAT_R32G32B32_SFLOAT;
constexpr VkFormat kVector2Format = VK_FORMAT_R32G32_SFLOAT;

}

pipeline::VertexLayout describeMeshVertexLayout()
{
    return pipeline::VertexLayout{
        static_cast<std::uint32_t>(sizeof(MeshVertex)),
        {pipeline::VertexAttribute{kPositionLocation, kVector3Format,
                                   static_cast<std::uint32_t>(offsetof(MeshVertex, positionModel))},
         pipeline::VertexAttribute{kNormalLocation, kVector3Format,
                                   static_cast<std::uint32_t>(offsetof(MeshVertex, normalModel))},
         pipeline::VertexAttribute{
             kTextureCoordinateLocation, kVector2Format,
             static_cast<std::uint32_t>(offsetof(MeshVertex, textureCoordinate))}}};
}

}
