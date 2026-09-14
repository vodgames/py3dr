#pragma once

#include "MeshData.hpp"

#include <filesystem>
#include <optional>
#include <string_view>

namespace py3d::geometry {

std::optional<MeshData> parseObjModel(std::string_view text);

std::optional<MeshData> readObjModel(const std::filesystem::path& path);

}
