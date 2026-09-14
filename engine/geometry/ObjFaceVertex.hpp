#pragma once

#include <cstddef>
#include <optional>
#include <string_view>

namespace py3d::geometry {

struct ObjElementCounts {
    std::size_t positionCount = 0;
    std::size_t textureCoordinateCount = 0;
    std::size_t normalCount = 0;
};

struct ObjFaceVertex {
    std::size_t positionIndex = 0;
    std::size_t textureCoordinateIndex = 0;
    std::size_t normalIndex = 0;
    bool hasTextureCoordinate = false;
    bool hasNormal = false;
};

std::optional<ObjFaceVertex> parseObjFaceVertex(std::string_view token,
                                                const ObjElementCounts& counts);

}
