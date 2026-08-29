#include <Texture.hpp>
#include <iostream>
#include <ostream>

Texture::Texture(const Image& image, const unsigned int textureWrap,
                 const unsigned int minFilter, const unsigned int magFilter) {
  glGenTextures(1, &textureID);
  glBindTexture(GL_TEXTURE_2D, textureID);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, textureWrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, textureWrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);

  if (image.getData() == nullptr) {
    std::cerr << "Failed to load texture" << std::endl;
    return;
  }

  const unsigned int format =
      TextureUtils::channelsToGLFormat(image.getChannels());

  glTexImage2D(GL_TEXTURE_2D, 0, static_cast<int>(format), image.getWidth(),
               image.getHeight(), 0, format, GL_UNSIGNED_BYTE, image.getData());
  const bool usesMipmaps = minFilter == GL_NEAREST_MIPMAP_NEAREST ||
                           minFilter == GL_LINEAR_MIPMAP_NEAREST ||
                           minFilter == GL_NEAREST_MIPMAP_LINEAR ||
                           minFilter == GL_LINEAR_MIPMAP_LINEAR;

  if (usesMipmaps) {
    glGenerateMipmap(GL_TEXTURE_2D);
  }
}

void Texture::bind() const { glBindTexture(GL_TEXTURE_2D, textureID); }
void Texture::unbind() const { glBindTexture(GL_TEXTURE_2D, 0); }

unsigned int TextureUtils::channelsToGLFormat(int channels) {
  switch (channels) {
    case 1:
      return GL_RED;
    case 2:
      return GL_RG;
    case 3:
      return GL_RGB;
    case 4:
      return GL_RGBA;
    default:
      throw std::runtime_error("Unsupported channel count: " +
                               std::to_string(channels));
  }
}
