#include "SceneFile.hpp"

#include "CameraSection.hpp"
#include "JsonFields.hpp"
#include "LightingSection.hpp"

#include <fstream>
#include <iterator>
#include <map>

namespace py3d::scene::file {
namespace {

constexpr const char* kMeshesField = "meshes";
constexpr const char* kMaterialsField = "materials";
constexpr const char* kObjectsField = "objects";
constexpr const char* kTextureField = "texture";
constexpr const char* kSurfaceColorField = "surfaceColor";
constexpr const char* kSpecularPowerField = "specularPower";
constexpr const char* kMeshField = "mesh";
constexpr const char* kMaterialField = "material";
constexpr const char* kPositionField = "position";
constexpr const char* kRotationField = "rotation";
constexpr const char* kScaleField = "scale";
constexpr const char* kSpinSpeedField = "spinSpeedRadiansPerSecond";
constexpr float kNoSpecularPower = 0.0f;
constexpr math::Vector3 kNeutralScale{1.0f, 1.0f, 1.0f};
constexpr math::Vector3 kNeutralSurfaceColor{1.0f, 1.0f, 1.0f};

using NameTable = std::map<std::string, std::size_t, std::less<>>;

struct ObjectTables {
    const NameTable& meshIndices;
    const NameTable& materialIndices;
};

Parsed<NameTable> readMeshes(const nlohmann::json& root, std::vector<std::string>& meshFileNames)
{
    const Parsed<const nlohmann::json*> section = readNamedSection(root, kMeshesField);
    if (!section.value.has_value()) {
        return Parsed<NameTable>{std::nullopt, section.errorMessage};
    }

    NameTable meshIndices;
    for (const auto& entry : section.value.value()->items()) {
        if (!entry.value().is_string() || entry.value().get<std::string>().empty()) {
            return fail<NameTable>(describeEntry(kMeshesField, entry.key()),
                                   "expected a non empty file name");
        }
        meshIndices.emplace(entry.key(), meshFileNames.size());
        meshFileNames.push_back(entry.value().get<std::string>());
    }
    return Parsed<NameTable>{meshIndices, {}};
}

Parsed<MaterialDescription> readMaterial(const nlohmann::json& node, const std::string& location)
{
    if (!node.is_object()) {
        return fail<MaterialDescription>(location, "expected an object");
    }

    const Parsed<std::string> textureFileName = readText(node, kTextureField, location);
    const Parsed<math::Vector3> surfaceColor =
        readVector(node, kSurfaceColorField, location, kNeutralSurfaceColor);
    const Parsed<float> specularPower =
        readNumber(node, kSpecularPowerField, location, kNoSpecularPower);

    const std::string firstError = findFirstError(
        {textureFileName.errorMessage, surfaceColor.errorMessage, specularPower.errorMessage});
    if (!firstError.empty()) {
        return Parsed<MaterialDescription>{std::nullopt, firstError};
    }
    return Parsed<MaterialDescription>{
        MaterialDescription{textureFileName.value.value(), surfaceColor.value.value(),
                            specularPower.value.value()},
        {}};
}

Parsed<NameTable> readMaterials(const nlohmann::json& root,
                                std::vector<MaterialDescription>& materials)
{
    const Parsed<const nlohmann::json*> section = readNamedSection(root, kMaterialsField);
    if (!section.value.has_value()) {
        return Parsed<NameTable>{std::nullopt, section.errorMessage};
    }

    NameTable materialIndices;
    for (const auto& entry : section.value.value()->items()) {
        const Parsed<MaterialDescription> material =
            readMaterial(entry.value(), describeEntry(kMaterialsField, entry.key()));
        if (!material.value.has_value()) {
            return Parsed<NameTable>{std::nullopt, material.errorMessage};
        }
        materialIndices.emplace(entry.key(), materials.size());
        materials.push_back(material.value.value());
    }
    return Parsed<NameTable>{materialIndices, {}};
}

Parsed<std::size_t> resolveName(const nlohmann::json& node,
                                const char* field,
                                const std::string& location,
                                const NameTable& names)
{
    const Parsed<std::string> name = readText(node, field, location);
    if (!name.value.has_value()) {
        return Parsed<std::size_t>{std::nullopt, name.errorMessage};
    }

    const NameTable::const_iterator found = names.find(name.value.value());
    if (found == names.end()) {
        return fail<std::size_t>(describeEntry(location, field),
                                 "unknown name \"" + name.value.value() + "\"");
    }
    return Parsed<std::size_t>{found->second, {}};
}

Parsed<SceneObject> readObject(const nlohmann::json& node,
                               const std::string& location,
                               const ObjectTables& tables)
{
    if (!node.is_object()) {
        return fail<SceneObject>(location, "expected an object");
    }

    const Parsed<std::size_t> meshIndex =
        resolveName(node, kMeshField, location, tables.meshIndices);
    const Parsed<std::size_t> materialIndex =
        resolveName(node, kMaterialField, location, tables.materialIndices);
    const Parsed<math::Vector3> positionWorld =
        readVector(node, kPositionField, location, math::Vector3{});
    const Parsed<math::Vector3> rotationRadians =
        readVector(node, kRotationField, location, math::Vector3{});
    const Parsed<math::Vector3> scaleFactors =
        readVector(node, kScaleField, location, kNeutralScale);
    const Parsed<float> spinSpeed = readNumber(node, kSpinSpeedField, location, 0.0f);

    const std::string firstError = findFirstError(
        {meshIndex.errorMessage, materialIndex.errorMessage, positionWorld.errorMessage,
         rotationRadians.errorMessage, scaleFactors.errorMessage, spinSpeed.errorMessage});
    if (!firstError.empty()) {
        return Parsed<SceneObject>{std::nullopt, firstError};
    }

    return Parsed<SceneObject>{
        SceneObject{Transform{positionWorld.value.value(), rotationRadians.value.value(),
                              scaleFactors.value.value()},
                    spinSpeed.value.value(), meshIndex.value.value(), materialIndex.value.value()},
        {}};
}

Parsed<std::vector<SceneObject>> readObjects(const nlohmann::json& root,
                                             const ObjectTables& tables)
{
    if (!root.contains(kObjectsField) || !root[kObjectsField].is_array()) {
        return fail<std::vector<SceneObject>>(kObjectsField, "expected an array");
    }
    if (root[kObjectsField].empty()) {
        return fail<std::vector<SceneObject>>(kObjectsField, "must declare at least one object");
    }

    std::vector<SceneObject> objects;
    for (std::size_t objectIndex = 0; objectIndex < root[kObjectsField].size(); ++objectIndex) {
        const Parsed<SceneObject> object = readObject(
            root[kObjectsField][objectIndex], describeIndex(kObjectsField, objectIndex), tables);
        if (!object.value.has_value()) {
            return Parsed<std::vector<SceneObject>>{std::nullopt, object.errorMessage};
        }
        objects.push_back(object.value.value());
    }
    return Parsed<std::vector<SceneObject>>{objects, {}};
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

SceneFileResult parseSceneDescription(std::string_view text, const SceneFileLimits& limits)
{
    const nlohmann::json root = nlohmann::json::parse(text, nullptr, false);
    if (root.is_discarded() || !root.is_object()) {
        return SceneFileResult{std::nullopt, "the scene is not a json object"};
    }

    SceneDescription description;
    const Parsed<CameraDescription> camera = readCameraSection(root);
    const Parsed<LightingDescription> lighting =
        readLightingSection(root, limits.maxLightCount);
    const Parsed<NameTable> meshIndices = readMeshes(root, description.meshFileNames);
    const Parsed<NameTable> materialIndices = readMaterials(root, description.materials);
    const std::string sectionError =
        findFirstError({camera.errorMessage, lighting.errorMessage, meshIndices.errorMessage,
                        materialIndices.errorMessage});
    if (!sectionError.empty()) {
        return SceneFileResult{std::nullopt, sectionError};
    }

    const Parsed<std::vector<SceneObject>> objects = readObjects(
        root, ObjectTables{meshIndices.value.value(), materialIndices.value.value()});
    if (!objects.value.has_value()) {
        return SceneFileResult{std::nullopt, objects.errorMessage};
    }

    description.camera = camera.value.value();
    description.lighting = lighting.value.value();
    description.objects = objects.value.value();
    return SceneFileResult{description, {}};
}

SceneFileResult readSceneFile(const std::filesystem::path& path, const SceneFileLimits& limits)
{
    const std::string text = readFileText(path);
    if (text.empty()) {
        return SceneFileResult{std::nullopt, "cannot read " + path.string()};
    }
    return parseSceneDescription(text, limits);
}

}
