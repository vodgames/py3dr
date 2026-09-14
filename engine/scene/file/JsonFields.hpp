#pragma once

#include "math/Vector3.hpp"

#include <nlohmann/json.hpp>

#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>

namespace py3d::scene::file {

template <typename ValueType>
struct Parsed {
    std::optional<ValueType> value;
    std::string errorMessage;
};

template <typename ValueType>
Parsed<ValueType> fail(std::string location, std::string_view reason)
{
    return Parsed<ValueType>{std::nullopt, location + ": " + std::string(reason)};
}

std::string findFirstError(std::initializer_list<std::string> messages);

std::string describeEntry(std::string_view section, std::string_view name);

std::string describeIndex(std::string_view section, std::size_t index);

Parsed<math::Vector3> readVector(const nlohmann::json& node,
                                 const char* field,
                                 const std::string& location,
                                 math::Vector3 fallback);

Parsed<float> readNumber(const nlohmann::json& node,
                         const char* field,
                         const std::string& location,
                         float fallback);

Parsed<std::string> readText(const nlohmann::json& node,
                             const char* field,
                             const std::string& location);

Parsed<const nlohmann::json*> readNamedSection(const nlohmann::json& root, const char* field);

}
