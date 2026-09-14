#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <vector>

namespace py3d::pipeline {

struct ShaderBinary {
    std::vector<std::uint32_t> words;
};

bool isValidShaderBinary(const std::vector<std::byte>& bytes);

std::optional<ShaderBinary> makeShaderBinary(const std::vector<std::byte>& bytes);

std::optional<ShaderBinary> readShaderBinary(const std::filesystem::path& path);

}
