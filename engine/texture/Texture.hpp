#pragma once

#include "Sampler.hpp"
#include "TextureData.hpp"
#include "memory/Image.hpp"
#include "memory/upload/ImageUploader.hpp"

#include <vulkan/vulkan.h>

namespace py3d::texture {

class Texture {
public:
    static Texture create(const memory::upload::ImageUploader& uploader,
                          const TextureData& textureData);

    Texture() = default;

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&&) noexcept = default;
    Texture& operator=(Texture&&) noexcept = default;

    bool isValid() const;
    VkImageView getImageView() const;
    VkSampler getSamplerHandle() const;

private:
    memory::Image m_image;
    Sampler m_sampler;
};

}
