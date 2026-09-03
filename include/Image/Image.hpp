#pragma once

#include <opencv2/core.hpp>
#include <string>

class Image {
 public:
  Image() = default;
  Image(const std::string& imagePath, bool flipVertically = true);
  Image(const Image& other) = default;
  Image(Image&& other) noexcept = default;
  Image& operator=(const Image& other) = default;
  Image& operator=(Image&& other) noexcept = default;

  Image(const cv::Mat& mat);
  Image& operator=(const cv::Mat& mat);

  int getWidth() const;
  int getHeight() const;
  int getChannels() const;
  unsigned char* getData() const;

  // Direct access to the underlying Mat (e.g. for OpenCV-based processing)
  const cv::Mat& getMat() const { return mat; }
  const std::string& getImagePath() const { return imagePath; }

 private:
  cv::Mat mat;
  std::string imagePath;
};
