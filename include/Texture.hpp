#pragma once

#include <glad/gl.h>

#include <Image/Image.hpp>
#include <string>

class Texture {
 public:
  Texture() : textureID(0) {}
  Texture(const Image& image, const unsigned int textureWrap = GL_REPEAT,
          const unsigned int minFilter = GL_LINEAR_MIPMAP_LINEAR,
          const unsigned int magFilter = GL_LINEAR);
  Texture(const std::string& path, const unsigned int textureWrap = GL_REPEAT,
          const unsigned int minFilter = GL_LINEAR_MIPMAP_LINEAR,
          const unsigned int magFilter = GL_LINEAR)
      : Texture(Image(path.c_str()), textureWrap, minFilter, magFilter) {}

  void bind() const;
  void unbind() const;
  unsigned int getID() const { return textureID; }

 private:
  unsigned int textureID;
};

namespace TextureUtils {
unsigned int channelsToGLFormat(int channels);
}  // namespace TextureUtils
