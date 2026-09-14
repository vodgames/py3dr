#pragma once

#include "ResourceRegistry.hpp"

#include <filesystem>

namespace py3d::resource {

template <typename ResourceType>
class ResourceLibrary {
public:
    using FileLoader = std::function<std::optional<ResourceType>(const std::filesystem::path&)>;

    ResourceLibrary(std::filesystem::path directory, FileLoader loadFile)
        : m_registry(makeResourceLoader(std::move(directory), std::move(loadFile)))
    {
    }

    ResourceHandle<ResourceType> acquire(std::string_view fileName)
    {
        return m_registry.acquire(fileName);
    }

    std::size_t countLoadedResources() const
    {
        return m_registry.countLoadedResources();
    }

private:
    static typename ResourceRegistry<ResourceType>::ResourceLoader makeResourceLoader(
        std::filesystem::path directory,
        FileLoader loadFile)
    {
        return [directory = std::move(directory), loadFile = std::move(loadFile)](
                   std::string_view fileName) { return loadFile(directory / fileName); };
    }

    ResourceRegistry<ResourceType> m_registry;
};

}
