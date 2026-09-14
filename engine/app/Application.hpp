#pragma once

#include <filesystem>

namespace py3d::app {

struct ApplicationSettings {
    std::filesystem::path shaderDirectory;
    std::filesystem::path modelDirectory;
    std::filesystem::path textureDirectory;
    std::filesystem::path sceneDirectory;
};

class Application {
public:
    explicit Application(const ApplicationSettings& settings);

    int run() const;

private:
    ApplicationSettings m_settings;
};

}
