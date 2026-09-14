#include "memory/upload/MeshBuffers.hpp"

#include "geometry/MeshBounds.hpp"

namespace py3d::memory::upload {

MeshBuffers MeshBuffers::create(const BufferUploader& uploader, const geometry::MeshData& mesh)
{
    if (mesh.vertices.empty() || mesh.indices.empty()) {
        return MeshBuffers();
    }

    MeshBuffers result;
    result.m_vertexBuffer = uploader.createDeviceLocalBuffer(BufferUploadRequest{
        mesh.vertices.data(), sizeof(geometry::MeshVertex) * mesh.vertices.size(),
        VK_BUFFER_USAGE_VERTEX_BUFFER_BIT});
    result.m_indexBuffer = uploader.createDeviceLocalBuffer(BufferUploadRequest{
        mesh.indices.data(), sizeof(std::uint32_t) * mesh.indices.size(),
        VK_BUFFER_USAGE_INDEX_BUFFER_BIT});
    result.m_indexCount = static_cast<std::uint32_t>(mesh.indices.size());
    result.m_boundsModel = geometry::computeMeshBounds(mesh);

    if (!result.isValid()) {
        return MeshBuffers();
    }
    return result;
}

bool MeshBuffers::isValid() const
{
    return m_vertexBuffer.isValid() && m_indexBuffer.isValid() && m_indexCount > 0;
}

VkBuffer MeshBuffers::getVertexBufferHandle() const
{
    return m_vertexBuffer.getHandle();
}

VkBuffer MeshBuffers::getIndexBufferHandle() const
{
    return m_indexBuffer.getHandle();
}

std::uint32_t MeshBuffers::getIndexCount() const
{
    return m_indexCount;
}

const math::Bounds& MeshBuffers::getBoundsModel() const
{
    return m_boundsModel;
}

}
