#include <Image/Image.hpp>
#include <iostream>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

Image::Image(const std::string& imagePath, bool flipVertically)
    : imagePath(imagePath) {
  mat = cv::imread(imagePath);
  if (mat.empty()) {
    std::cerr << "Failed to load image: " << imagePath << std::endl;
    return;
  }

  // OpenCV loads in BGR(A); convert to RGB(A) for OpenGL
  if (mat.channels() == 3) {
    cv::cvtColor(mat, mat, cv::COLOR_BGR2RGB);
  } else if (mat.channels() == 4) {
    cv::cvtColor(mat, mat, cv::COLOR_BGRA2RGBA);
  }

  if (flipVertically) {
    cv::flip(mat, mat, 0);
  }
}

Image::Image(const cv::Mat& mat) : mat(mat) {}

Image& Image::operator=(const cv::Mat& mat) {
  this->mat = mat;
  return *this;
}

int Image::getWidth() const { return mat.cols; }
int Image::getHeight() const { return mat.rows; }
int Image::getChannels() const { return mat.channels(); }
unsigned char* Image::getData() const {
  return mat.empty() ? nullptr : mat.data;
}
