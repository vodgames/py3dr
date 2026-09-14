#include "JsonFields.hpp"

namespace py3d::scene::file {
namespace {

constexpr std::size_t kVectorComponentCount = 3;

std::string describeField(const std::string& location, const char* field)
{
    return location + "." + field;
}

}

std::string findFirstError(std::initializer_list<std::string> messages)
{
    for (const std::string& message : messages) {
        if (!message.empty()) {
            return message;
        }
    }
    return {};
}

std::string describeEntry(std::string_view section, std::string_view name)
{
    return std::string(section) + "." + std::string(name);
}

std::string describeIndex(std::string_view section, std::size_t index)
{
    return std::string(section) + "[" + std::to_string(index) + "]";
}

Parsed<math::Vector3> readVector(const nlohmann::json& node,
                                 const char* field,
                                 const std::string& location,
                                 math::Vector3 fallback)
{
    if (!node.contains(field)) {
        return Parsed<math::Vector3>{fallback, {}};
    }

    const nlohmann::json& value = node[field];
    if (!value.is_array() || value.size() != kVectorComponentCount) {
        return fail<math::Vector3>(describeField(location, field),
                                   "expected an array of three numbers");
    }
    for (const nlohmann::json& component : value) {
        if (!component.is_number()) {
            return fail<math::Vector3>(describeField(location, field), "expected a number");
        }
    }
    return Parsed<math::Vector3>{
        math::Vector3{value[0].get<float>(), value[1].get<float>(), value[2].get<float>()}, {}};
}

Parsed<float> readNumber(const nlohmann::json& node,
                         const char* field,
                         const std::string& location,
                         float fallback)
{
    if (!node.contains(field)) {
        return Parsed<float>{fallback, {}};
    }
    if (!node[field].is_number()) {
        return fail<float>(describeField(location, field), "expected a number");
    }
    return Parsed<float>{node[field].get<float>(), {}};
}

Parsed<std::string> readText(const nlohmann::json& node,
                             const char* field,
                             const std::string& location)
{
    if (!node.contains(field) || !node[field].is_string()) {
        return fail<std::string>(describeField(location, field), "expected a string");
    }
    if (node[field].get<std::string>().empty()) {
        return fail<std::string>(describeField(location, field), "must not be empty");
    }
    return Parsed<std::string>{node[field].get<std::string>(), {}};
}

Parsed<const nlohmann::json*> readNamedSection(const nlohmann::json& root, const char* field)
{
    if (!root.contains(field) || !root[field].is_object()) {
        return fail<const nlohmann::json*>(field, "expected an object mapping names to entries");
    }
    if (root[field].empty()) {
        return fail<const nlohmann::json*>(field, "must declare at least one entry");
    }
    return Parsed<const nlohmann::json*>{&root[field], {}};
}

}
