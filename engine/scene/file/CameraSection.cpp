#include "CameraSection.hpp"

#include <array>

namespace py3d::scene::file {
namespace {

constexpr const char* kCameraField = "camera";
constexpr const char* kPositionField = "position";

struct NumberField {
    const char* name;
    float CameraDescription::*member;
};

constexpr std::array<NumberField, 7> kNumberFields{
    NumberField{"yawRadians", &CameraDescription::yawRadians},
    NumberField{"pitchRadians", &CameraDescription::pitchRadians},
    NumberField{"moveSpeedUnitsPerSecond", &CameraDescription::moveSpeedUnitsPerSecond},
    NumberField{"lookSensitivityRadiansPerPixel",
                &CameraDescription::lookSensitivityRadiansPerPixel},
    NumberField{"verticalFieldOfViewRadians", &CameraDescription::verticalFieldOfViewRadians},
    NumberField{"nearPlaneDistance", &CameraDescription::nearPlaneDistance},
    NumberField{"farPlaneDistance", &CameraDescription::farPlaneDistance}};

Parsed<CameraDescription> readCameraFields(const nlohmann::json& node)
{
    CameraDescription camera;
    const Parsed<math::Vector3> positionWorld =
        readVector(node, kPositionField, kCameraField, camera.positionWorld);
    if (!positionWorld.value.has_value()) {
        return Parsed<CameraDescription>{std::nullopt, positionWorld.errorMessage};
    }
    camera.positionWorld = positionWorld.value.value();

    for (const NumberField& field : kNumberFields) {
        const Parsed<float> number =
            readNumber(node, field.name, kCameraField, camera.*field.member);
        if (!number.value.has_value()) {
            return Parsed<CameraDescription>{std::nullopt, number.errorMessage};
        }
        camera.*field.member = number.value.value();
    }
    return Parsed<CameraDescription>{camera, {}};
}

}

Parsed<CameraDescription> readCameraSection(const nlohmann::json& root)
{
    if (!root.contains(kCameraField)) {
        return Parsed<CameraDescription>{CameraDescription{}, {}};
    }
    if (!root[kCameraField].is_object()) {
        return fail<CameraDescription>(kCameraField, "expected an object");
    }
    return readCameraFields(root[kCameraField]);
}

}
