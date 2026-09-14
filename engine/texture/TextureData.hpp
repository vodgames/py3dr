#pragma once

#include <cstdint>
#include <vector>

namespace py3d::texture {

struct TextureData {
    std::vector<std::uint8_t> pixels;
    std::uint32_t widthPixels = 0;
    std::uint32_t heightPixels = 0;
};

}
