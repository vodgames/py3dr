#include "app/Application.hpp"

#include <filesystem>

namespace {

constexpr const char* kShaderDirectoryName = "shaders";
constexpr const char* kModelDirectoryName = "models";
constexpr const char* kTextureDirectoryName = "textures";
constexpr const char* kSceneDirectoryName = "scenes";

std::filesystem::path resolveResourceDirectory(int argumentCount,
                                               char** arguments,
                                               const char* directoryName)
{
    if (argumentCount < 1 || arguments[0] == nullptr) {
        return std::filesystem::path(directoryName);
    }
    return std::filesystem::path(arguments[0]).parent_path() / directoryName;
}

}

int main(int argumentCount, char** arguments)
{
    const py3d::app::Application application{py3d::app::ApplicationSettings{
        resolveResourceDirectory(argumentCount, arguments, kShaderDirectoryName),
        resolveResourceDirectory(argumentCount, arguments, kModelDirectoryName),
        resolveResourceDirectory(argumentCount, arguments, kTextureDirectoryName),
        resolveResourceDirectory(argumentCount, arguments, kSceneDirectoryName)}};
    return application.run();
}
