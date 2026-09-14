#include "ObjFaceVertex.hpp"

#include <sstream>
#include <string>

namespace py3d::geometry {
namespace {

constexpr char kIndexSeparator = '/';

struct FaceVertexTokens {
    std::string positionText;
    std::string textureCoordinateText;
    std::string normalText;
};

std::optional<long long> parseInteger(const std::string& text)
{
    if (text.empty()) {
        return std::nullopt;
    }

    std::istringstream stream(text);
    long long value = 0;
    if (!(stream >> value)) {
        return std::nullopt;
    }
    return value;
}

std::optional<std::size_t> resolveIndex(const std::string& text, std::size_t availableCount)
{
    const std::optional<long long> rawIndex = parseInteger(text);
    if (!rawIndex.has_value() || rawIndex.value() == 0) {
        return std::nullopt;
    }

    const long long signedCount = static_cast<long long>(availableCount);
    const long long resolved =
        rawIndex.value() > 0 ? rawIndex.value() - 1 : signedCount + rawIndex.value();
    if (resolved < 0 || resolved >= signedCount) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(resolved);
}

FaceVertexTokens splitFaceVertexToken(std::string_view token)
{
    std::istringstream tokenStream{std::string(token)};
    FaceVertexTokens tokens;
    std::getline(tokenStream, tokens.positionText, kIndexSeparator);
    std::getline(tokenStream, tokens.textureCoordinateText, kIndexSeparator);
    std::getline(tokenStream, tokens.normalText, kIndexSeparator);
    return tokens;
}

}

std::optional<ObjFaceVertex> parseObjFaceVertex(std::string_view token,
                                                const ObjElementCounts& counts)
{
    const FaceVertexTokens tokens = splitFaceVertexToken(token);
    const std::optional<std::size_t> positionIndex =
        resolveIndex(tokens.positionText, counts.positionCount);
    if (!positionIndex.has_value()) {
        return std::nullopt;
    }

    ObjFaceVertex faceVertex{};
    faceVertex.positionIndex = positionIndex.value();

    if (!tokens.textureCoordinateText.empty()) {
        const std::optional<std::size_t> textureCoordinateIndex =
            resolveIndex(tokens.textureCoordinateText, counts.textureCoordinateCount);
        if (!textureCoordinateIndex.has_value()) {
            return std::nullopt;
        }
        faceVertex.textureCoordinateIndex = textureCoordinateIndex.value();
        faceVertex.hasTextureCoordinate = true;
    }

    if (tokens.normalText.empty()) {
        return faceVertex;
    }

    const std::optional<std::size_t> normalIndex =
        resolveIndex(tokens.normalText, counts.normalCount);
    if (!normalIndex.has_value()) {
        return std::nullopt;
    }
    faceVertex.normalIndex = normalIndex.value();
    faceVertex.hasNormal = true;
    return faceVertex;
}

}
