#include "Texture.hpp"

#include "ImageFile.hpp"

namespace py3d::texture {
namespace {

constexpr VkFormat kTextureFormat = VK_FORMAT_R8G8B8A8_SRGB;

bool hasExpectedPixelCount(const TextureData& textureData)
{
    return textureData.pixels.size() ==
           computePixelSizeBytes(textureData.widthPixels, textureData.heightPixels);
}

}

Texture Texture::create(const memory::upload::ImageUploader& uploader,
                        const TextureData& textureData)
{
    if (textureData.widthPixels == 0 || textureData.heightPixels == 0 ||
        !hasExpectedPixelCount(textureData)) {
        return Texture();
    }

    memory::Image image = uploader.createSampledImage(memory::upload::ImageUploadRequest{
        textureData.pixels.data(), textureData.pixels.size(),
        VkExtent2D{textureData.widthPixels, textureData.heightPixels}, kTextureFormat});
    if (!image.isValid()) {
        return Texture();
    }

    Texture result;
    result.m_image = std::move(image);
    result.m_sampler = Sampler::create(SamplerSettings{uploader.getPhysicalDevice(),
                                                      uploader.getDevice(),
                                                      result.m_image.getMipLevelCount()});
    if (!result.m_sampler.isValid()) {
        return Texture();
    }
    return result;
}

bool Texture::isValid() const
{
    return m_image.isValid() && m_sampler.isValid();
}

VkImageView Texture::getImageView() const
{
    return m_image.getImageView();
}

VkSampler Texture::getSamplerHandle() const
{
    return m_sampler.getHandle();
}

}
