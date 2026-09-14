#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace py3d::resource {

template <typename ResourceType>
using ResourceHandle = std::shared_ptr<const ResourceType>;

template <typename ResourceType>
class ResourceRegistry {
public:
    using ResourceLoader = std::function<std::optional<ResourceType>(std::string_view)>;

    explicit ResourceRegistry(ResourceLoader loadResource)
        : m_loadResource(std::move(loadResource))
    {
    }

    ResourceHandle<ResourceType> acquire(std::string_view name)
    {
        if (name.empty() || !m_loadResource) {
            return {};
        }

        const ResourceHandle<ResourceType> cachedResource = findLiveResource(name);
        if (cachedResource != nullptr) {
            return cachedResource;
        }

        std::optional<ResourceType> loadedResource = m_loadResource(name);
        if (!loadedResource.has_value()) {
            return {};
        }

        const ResourceHandle<ResourceType> resource =
            std::make_shared<const ResourceType>(std::move(loadedResource.value()));
        m_resources.insert_or_assign(std::string(name), resource);
        return resource;
    }

    std::size_t countLoadedResources() const
    {
        return static_cast<std::size_t>(
            std::count_if(m_resources.begin(), m_resources.end(),
                          [](const auto& entry) { return !entry.second.expired(); }));
    }

private:
    ResourceHandle<ResourceType> findLiveResource(std::string_view name) const
    {
        const auto entry = m_resources.find(name);
        if (entry == m_resources.end()) {
            return {};
        }
        return entry->second.lock();
    }

    ResourceLoader m_loadResource;
    std::map<std::string, std::weak_ptr<const ResourceType>, std::less<>> m_resources;
};

}
