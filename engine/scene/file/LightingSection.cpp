#include "LightingSection.hpp"

#include <vector>

namespace py3d::scene::file {
namespace {

constexpr const char* kLightingField = "lighting";
constexpr const char* kAmbientFactorField = "ambientFactor";
constexpr const char* kLightsField = "lights";
constexpr const char* kPositionField = "position";
constexpr const char* kColorField = "color";
constexpr const char* kRangeField = "rangeWorld";
constexpr const char* kIntensityField = "intensity";
constexpr const char* kOrbitSpeedField = "orbitSpeedRadiansPerSecond";

using LightDescriptions = std::vector<LightDescription>;

Parsed<LightDescription> readLight(const nlohmann::json& node, const std::string& location)
{
    if (!node.is_object()) {
        return fail<LightDescription>(location, "expected an object");
    }

    const LightDescription fallback;
    const Parsed<math::Vector3> positionWorld =
        readVector(node, kPositionField, location, fallback.positionWorld);
    const Parsed<math::Vector3> color = readVector(node, kColorField, location, fallback.color);
    const Parsed<float> rangeWorld = readNumber(node, kRangeField, location, fallback.rangeWorld);
    const Parsed<float> intensity = readNumber(node, kIntensityField, location, fallback.intensity);
    const Parsed<float> orbitSpeed =
        readNumber(node, kOrbitSpeedField, location, fallback.orbitSpeedRadiansPerSecond);

    const std::string firstError =
        findFirstError({positionWorld.errorMessage, color.errorMessage, rangeWorld.errorMessage,
                        intensity.errorMessage, orbitSpeed.errorMessage});
    if (!firstError.empty()) {
        return Parsed<LightDescription>{std::nullopt, firstError};
    }
    return Parsed<LightDescription>{
        LightDescription{positionWorld.value.value(), color.value.value(), rangeWorld.value.value(),
                         intensity.value.value(), orbitSpeed.value.value()},
        {}};
}

Parsed<LightDescriptions> readLights(const nlohmann::json& node, std::size_t maxLightCount)
{
    const std::string location = describeEntry(kLightingField, kLightsField);
    if (!node.contains(kLightsField)) {
        return Parsed<LightDescriptions>{LightDescriptions{}, {}};
    }
    if (!node[kLightsField].is_array()) {
        return fail<LightDescriptions>(location, "expected an array");
    }
    if (node[kLightsField].size() > maxLightCount) {
        return fail<LightDescriptions>(
            location, "declares more than the " + std::to_string(maxLightCount) +
                          " lights the renderer was built for");
    }

    LightDescriptions lights;
    for (std::size_t lightIndex = 0; lightIndex < node[kLightsField].size(); ++lightIndex) {
        const Parsed<LightDescription> light =
            readLight(node[kLightsField][lightIndex], describeIndex(location, lightIndex));
        if (!light.value.has_value()) {
            return Parsed<LightDescriptions>{std::nullopt, light.errorMessage};
        }
        lights.push_back(light.value.value());
    }
    return Parsed<LightDescriptions>{lights, {}};
}

Parsed<LightingDescription> readLightingFields(const nlohmann::json& node,
                                               std::size_t maxLightCount)
{
    const LightingDescription fallback;
    const Parsed<float> ambientFactor =
        readNumber(node, kAmbientFactorField, kLightingField, fallback.ambientFactor);
    const Parsed<LightDescriptions> lights = readLights(node, maxLightCount);

    const std::string firstError =
        findFirstError({ambientFactor.errorMessage, lights.errorMessage});
    if (!firstError.empty()) {
        return Parsed<LightingDescription>{std::nullopt, firstError};
    }
    return Parsed<LightingDescription>{
        LightingDescription{ambientFactor.value.value(), lights.value.value()}, {}};
}

}

Parsed<LightingDescription> readLightingSection(const nlohmann::json& root,
                                                std::size_t maxLightCount)
{
    if (!root.contains(kLightingField)) {
        return Parsed<LightingDescription>{LightingDescription{}, {}};
    }
    if (!root[kLightingField].is_object()) {
        return fail<LightingDescription>(kLightingField, "expected an object");
    }
    return readLightingFields(root[kLightingField], maxLightCount);
}

}
