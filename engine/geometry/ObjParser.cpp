#include "ObjParser.hpp"

#include "ObjFaceVertex.hpp"

#include <array>
#include <fstream>
#include <map>
#include <sstream>
#include <string>

namespace py3d::geometry {
namespace {

constexpr std::size_t kTriangleVertexCount = 3;
constexpr const char* kPositionKeyword = "v";
constexpr const char* kTextureCoordinateKeyword = "vt";
constexpr const char* kNormalKeyword = "vn";
constexpr const char* kFaceKeyword = "f";
constexpr float kTextureCoordinateTopEdge = 1.0f;
constexpr std::size_t kFaceVertexIndexCount = 3;

using Triangle = std::array<ObjFaceVertex, kTriangleVertexCount>;
using SharedVertexKey = std::array<std::size_t, kFaceVertexIndexCount>;

class ObjModelBuilder {
public:
    bool addLine(const std::string& line);
    std::optional<MeshData> buildMesh();

private:
    bool addPosition(std::istringstream& values);
    bool addTextureCoordinate(std::istringstream& values);
    bool addNormal(std::istringstream& values);
    bool addFace(std::istringstream& values);
    ObjElementCounts describeElementCounts() const;
    math::Vector3 computeTriangleNormal(const Triangle& triangle) const;
    MeshVertex buildVertex(const ObjFaceVertex& faceVertex, math::Vector3 normalModel) const;
    void appendTriangle(const Triangle& triangle);
    std::uint32_t appendSharedVertex(const ObjFaceVertex& faceVertex);
    std::uint32_t appendUniqueVertex(const MeshVertex& vertex);

    std::vector<math::Vector3> m_positions;
    std::vector<math::Vector2> m_textureCoordinates;
    std::vector<math::Vector3> m_normals;
    std::vector<Triangle> m_triangles;
    MeshData m_mesh;
    std::map<SharedVertexKey, std::uint32_t> m_sharedVertices;
};

bool ObjModelBuilder::addLine(const std::string& line)
{
    std::istringstream values(line);
    std::string keyword;
    if (!(values >> keyword)) {
        return true;
    }
    if (keyword == kPositionKeyword) {
        return addPosition(values);
    }
    if (keyword == kTextureCoordinateKeyword) {
        return addTextureCoordinate(values);
    }
    if (keyword == kNormalKeyword) {
        return addNormal(values);
    }
    if (keyword == kFaceKeyword) {
        return addFace(values);
    }
    return true;
}

bool ObjModelBuilder::addPosition(std::istringstream& values)
{
    math::Vector3 position{};
    if (!(values >> position.x >> position.y >> position.z)) {
        return false;
    }
    m_positions.push_back(position);
    return true;
}

bool ObjModelBuilder::addTextureCoordinate(std::istringstream& values)
{
    math::Vector2 textureCoordinate{};
    if (!(values >> textureCoordinate.x >> textureCoordinate.y)) {
        return false;
    }
    m_textureCoordinates.push_back(
        math::Vector2{textureCoordinate.x, kTextureCoordinateTopEdge - textureCoordinate.y});
    return true;
}

bool ObjModelBuilder::addNormal(std::istringstream& values)
{
    math::Vector3 normal{};
    if (!(values >> normal.x >> normal.y >> normal.z)) {
        return false;
    }
    m_normals.push_back(normal);
    return true;
}

ObjElementCounts ObjModelBuilder::describeElementCounts() const
{
    return ObjElementCounts{m_positions.size(), m_textureCoordinates.size(), m_normals.size()};
}

bool ObjModelBuilder::addFace(std::istringstream& values)
{
    std::vector<ObjFaceVertex> corners;
    std::string token;
    while (values >> token) {
        const std::optional<ObjFaceVertex> corner =
            parseObjFaceVertex(token, describeElementCounts());
        if (!corner.has_value()) {
            return false;
        }
        corners.push_back(corner.value());
    }
    if (corners.size() < kTriangleVertexCount) {
        return false;
    }

    for (std::size_t cornerIndex = 2; cornerIndex < corners.size(); ++cornerIndex) {
        m_triangles.push_back(Triangle{corners[0], corners[cornerIndex - 1], corners[cornerIndex]});
    }
    return true;
}

math::Vector3 ObjModelBuilder::computeTriangleNormal(const Triangle& triangle) const
{
    const math::Vector3 first = m_positions[triangle[0].positionIndex];
    const math::Vector3 second = m_positions[triangle[1].positionIndex];
    const math::Vector3 third = m_positions[triangle[2].positionIndex];
    return math::normalize(math::computeCrossProduct(math::subtract(second, first),
                                                     math::subtract(third, first)));
}

MeshVertex ObjModelBuilder::buildVertex(const ObjFaceVertex& faceVertex,
                                        math::Vector3 normalModel) const
{
    const math::Vector2 textureCoordinate =
        faceVertex.hasTextureCoordinate ? m_textureCoordinates[faceVertex.textureCoordinateIndex]
                                        : math::Vector2{};
    return MeshVertex{m_positions[faceVertex.positionIndex], normalModel, textureCoordinate};
}

std::uint32_t ObjModelBuilder::appendUniqueVertex(const MeshVertex& vertex)
{
    m_mesh.vertices.push_back(vertex);
    return static_cast<std::uint32_t>(m_mesh.vertices.size() - 1);
}

std::uint32_t ObjModelBuilder::appendSharedVertex(const ObjFaceVertex& faceVertex)
{
    const SharedVertexKey key{faceVertex.positionIndex, faceVertex.textureCoordinateIndex,
                              faceVertex.normalIndex};
    const auto knownVertex = m_sharedVertices.find(key);
    if (knownVertex != m_sharedVertices.end()) {
        return knownVertex->second;
    }

    const std::uint32_t vertexIndex =
        appendUniqueVertex(buildVertex(faceVertex, m_normals[faceVertex.normalIndex]));
    m_sharedVertices.emplace(key, vertexIndex);
    return vertexIndex;
}

void ObjModelBuilder::appendTriangle(const Triangle& triangle)
{
    const bool hasNormals =
        triangle[0].hasNormal && triangle[1].hasNormal && triangle[2].hasNormal;
    if (hasNormals) {
        for (const ObjFaceVertex& corner : triangle) {
            m_mesh.indices.push_back(appendSharedVertex(corner));
        }
        return;
    }

    const math::Vector3 faceNormal = computeTriangleNormal(triangle);
    for (const ObjFaceVertex& corner : triangle) {
        m_mesh.indices.push_back(appendUniqueVertex(buildVertex(corner, faceNormal)));
    }
}

std::optional<MeshData> ObjModelBuilder::buildMesh()
{
    if (m_triangles.empty()) {
        return std::nullopt;
    }

    for (const Triangle& triangle : m_triangles) {
        appendTriangle(triangle);
    }
    return m_mesh;
}

std::string readFileText(const std::filesystem::path& path)
{
    std::ifstream file(path);
    if (!file.is_open()) {
        return {};
    }
    return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

}

std::optional<MeshData> parseObjModel(std::string_view text)
{
    ObjModelBuilder builder;
    std::istringstream textStream{std::string(text)};
    std::string line;
    while (std::getline(textStream, line)) {
        if (!builder.addLine(line)) {
            return std::nullopt;
        }
    }
    return builder.buildMesh();
}

std::optional<MeshData> readObjModel(const std::filesystem::path& path)
{
    const std::string text = readFileText(path);
    if (text.empty()) {
        return std::nullopt;
    }
    return parseObjModel(text);
}

}
