#pragma once

#include "TextureData.hpp"

#include <cstddef>
#include <filesystem>
#include <optional>

namespace py3d::texture {

constexpr std::size_t kChannelsPerPixel = 4;

std::size_t computePixelSizeBytes(std::uint32_t widthPixels, std::uint32_t heightPixels);

std::optional<TextureData> readImageFile(const std::filesystem::path& path);

}
