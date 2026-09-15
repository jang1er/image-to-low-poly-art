#pragma once

#include <glad/gl.h>

#include <Image/Image.hpp>
#include <memory>
#include <string>

class Texture {
 public:
  Texture() = default;
  explicit Texture(unsigned int textureID, int width, int height);
  Texture(const Image& image, const unsigned int textureWrap = GL_REPEAT,
          const unsigned int minFilter = GL_LINEAR_MIPMAP_LINEAR,
          const unsigned int magFilter = GL_LINEAR);
  Texture(const std::string& path, const unsigned int textureWrap = GL_REPEAT,
          const unsigned int minFilter = GL_LINEAR_MIPMAP_LINEAR,
          const unsigned int magFilter = GL_LINEAR)
      : Texture(Image(path), textureWrap, minFilter, magFilter) {}

  void bind() const;
  void unbind() const;
  unsigned int getID() const { return textureID ? *textureID : 0; }
  int getWidth() const { return width; }
  int getHeight() const { return height; }

 private:
  struct TextureDeleter {
    void operator()(unsigned int* textureID) const;
  };

  std::shared_ptr<unsigned int> textureID;
  int width, height;
};
