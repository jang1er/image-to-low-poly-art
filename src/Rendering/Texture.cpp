#include <Texture.hpp>
#include <iostream>
#include <ostream>

#include "Conversion.hpp"

void Texture::TextureDeleter::operator()(unsigned int* textureID) const {
  if (textureID != nullptr && *textureID != 0) {
    glDeleteTextures(1, textureID);
  }
  delete textureID;
}

Texture::Texture(unsigned int textureID, int width, int height)
    : textureID(new unsigned int(textureID), TextureDeleter{}),
      width(width),
      height(height) {}

Texture::Texture(const Image& image, const unsigned int textureWrap,
                 const unsigned int minFilter, const unsigned int magFilter) {
  textureID =
      std::shared_ptr<unsigned int>(new unsigned int(0), TextureDeleter{});
  glGenTextures(1, textureID.get());
  glBindTexture(GL_TEXTURE_2D, *textureID);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, textureWrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, textureWrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);

  if (image.getData() == nullptr) {
    std::cerr << "Failed to load texture" << std::endl;
    return;
  }

  const unsigned int format =
      Conversion::Texture::channelsToGLFormat(image.getChannels());

  glTexImage2D(GL_TEXTURE_2D, 0, static_cast<int>(format), image.getWidth(),
               image.getHeight(), 0, format, GL_UNSIGNED_BYTE, image.getData());
  const bool usesMipmaps = minFilter == GL_NEAREST_MIPMAP_NEAREST ||
                           minFilter == GL_LINEAR_MIPMAP_NEAREST ||
                           minFilter == GL_NEAREST_MIPMAP_LINEAR ||
                           minFilter == GL_LINEAR_MIPMAP_LINEAR;

  if (usesMipmaps) {
    glGenerateMipmap(GL_TEXTURE_2D);
  }
  width = image.getWidth();
  height = image.getHeight();
}

void Texture::bind() const { glBindTexture(GL_TEXTURE_2D, getID()); }
void Texture::unbind() const { glBindTexture(GL_TEXTURE_2D, 0); }
