#include "ImageFile.hpp"

#define STB_IMAGE_IMPLEMENTATION
#define STBI_NO_STDIO_WRITE
#include <stb_image.h>

namespace py3d::texture {
namespace {

constexpr int kForcedChannelCount = static_cast<int>(kChannelsPerPixel);

TextureData buildTextureData(const stbi_uc* decodedPixels, int widthPixels, int heightPixels)
{
    const std::size_t sizeBytes = computePixelSizeBytes(static_cast<std::uint32_t>(widthPixels),
                                                        static_cast<std::uint32_t>(heightPixels));
    return TextureData{std::vector<std::uint8_t>(decodedPixels, decodedPixels + sizeBytes),
                       static_cast<std::uint32_t>(widthPixels),
                       static_cast<std::uint32_t>(heightPixels)};
}

}

std::size_t computePixelSizeBytes(std::uint32_t widthPixels, std::uint32_t heightPixels)
{
    return static_cast<std::size_t>(widthPixels) * heightPixels * kChannelsPerPixel;
}

std::optional<TextureData> readImageFile(const std::filesystem::path& path)
{
    int widthPixels = 0;
    int heightPixels = 0;
    int fileChannelCount = 0;
    stbi_uc* decodedPixels = stbi_load(path.string().c_str(), &widthPixels, &heightPixels,
                                       &fileChannelCount, kForcedChannelCount);
    if (decodedPixels == nullptr) {
        return std::nullopt;
    }

    const std::optional<TextureData> textureData =
        widthPixels > 0 && heightPixels > 0
            ? std::optional<TextureData>(buildTextureData(decodedPixels, widthPixels, heightPixels))
            : std::nullopt;
    stbi_image_free(decodedPixels);
    return textureData;
}

}
