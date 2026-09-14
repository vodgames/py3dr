#pragma once

#include "memory/Buffer.hpp"
#include "memory/upload/BufferUploader.hpp"
#include "geometry/MeshData.hpp"
#include "math/Bounds.hpp"

#include <cstdint>

namespace py3d::memory::upload {

class MeshBuffers {
public:
    static MeshBuffers create(const BufferUploader& uploader, const geometry::MeshData& mesh);

    MeshBuffers() = default;

    MeshBuffers(const MeshBuffers&) = delete;
    MeshBuffers& operator=(const MeshBuffers&) = delete;
    MeshBuffers(MeshBuffers&& other) noexcept = default;
    MeshBuffers& operator=(MeshBuffers&& other) noexcept = default;

    bool isValid() const;
    VkBuffer getVertexBufferHandle() const;
    VkBuffer getIndexBufferHandle() const;
    std::uint32_t getIndexCount() const;
    const math::Bounds& getBoundsModel() const;

private:
    Buffer m_vertexBuffer;
    Buffer m_indexBuffer;
    std::uint32_t m_indexCount = 0;
    math::Bounds m_boundsModel;
};

}
