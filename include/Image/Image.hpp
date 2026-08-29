#pragma once

#include <utility>
class Image {
 public:
  Image(const char *imagePath, const bool flipVertically = true);
  Image(const Image &other);
  Image &operator=(Image other);
  Image(Image &&other) noexcept;
  Image &operator=(Image &&other) noexcept;
  ~Image();

  int getWidth() const;
  int getHeight() const;
  int getChannels() const;
  unsigned char *getData() const;

 private:
  int width;
  int height;
  int channels;
  unsigned char *data;

  void loadImage(const char *imagePath);
  friend void swap(Image &first, Image &second) noexcept {
    using std::swap;
    swap(first.width, second.width);
    swap(first.height, second.height);
    swap(first.channels, second.channels);
    swap(first.data, second.data);
  }
};
