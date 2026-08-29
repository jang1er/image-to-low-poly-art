#include <stb_image.h>

#include <Image/Image.hpp>
#include <algorithm>
#include <iostream>

Image::Image(const char *imagePath, const bool flipVertically)
    : width(0), height(0), channels(0), data(nullptr) {
  stbi_set_flip_vertically_on_load(flipVertically);
  loadImage(imagePath);
}

Image::~Image() {
  if (data) {
    delete[] data;
  }
}

void Image::loadImage(const char *imagePath) {
  auto buffer = stbi_load(imagePath, &width, &height, &channels, 0);
  if (!buffer) {
    std::cout << "Failed to load image: " << imagePath << std::endl;
    data = nullptr;
    return;
  }
  data = new unsigned char[width * height * channels];
  std::copy(buffer, buffer + (width * height * channels),
            data);  // copy into self managed memory
  stbi_image_free(buffer);
}

Image::Image(const Image &other)
    : width(other.width), height(other.height), channels(other.channels) {
  if (other.data) {
    data = new unsigned char[width * height * channels];
    std::copy(other.data, other.data + (width * height * channels), data);
  } else {
    data = nullptr;
  }
}

Image &Image::operator=(Image other) {
  swap(*this, other);
  return *this;
}

Image::Image(Image &&other) noexcept
    : width(other.width),
      height(other.height),
      channels(other.channels),
      data(other.data) {
  other.data = nullptr;
  other.width = 0;
  other.height = 0;
  other.channels = 0;
}

Image &Image::operator=(Image &&other) noexcept {
  if (this != &other) {
    if (data) {
      delete[] data;
    }
    width = other.width;
    height = other.height;
    channels = other.channels;
    data = other.data;

    other.data = nullptr;
    other.width = 0;
    other.height = 0;
    other.channels = 0;
  }
  return *this;
}

int Image::getHeight() const { return height; }
int Image::getWidth() const { return width; }

int Image::getChannels() const { return channels; }

unsigned char *Image::getData() const { return data; }
