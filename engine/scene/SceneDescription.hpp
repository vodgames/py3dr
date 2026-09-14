#pragma once

#include "LightingDescription.hpp"
#include "SceneObject.hpp"
#include "math/Vector3.hpp"

#include <string>
#include <vector>

namespace py3d::scene {

struct MaterialDescription {
    std::string textureFileName;
    math::Vector3 surfaceColor{};
    float specularPower = 0.0f;
};

struct CameraDescription {
    math::Vector3 positionWorld{0.0f, 1.2f, 3.0f};
    float yawRadians = 0.0f;
    float pitchRadians = -0.35f;
    float moveSpeedUnitsPerSecond = 3.0f;
    float lookSensitivityRadiansPerPixel = 0.0025f;
    float verticalFieldOfViewRadians = 1.04719755f;
    float nearPlaneDistance = 0.1f;
    float farPlaneDistance = 100.0f;
};

struct SceneDescription {
    CameraDescription camera;
    LightingDescription lighting;
    std::vector<std::string> meshFileNames;
    std::vector<MaterialDescription> materials;
    std::vector<SceneObject> objects;
};

}
