#include <Image/Image.hpp>
#include <Texture.hpp>
#include <filesystem>
#include <iostream>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include "spdlog/spdlog.h"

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

Image Image::fromTexture(const Texture& texture, int channels,
                         bool flipVertically) {
  cv::Mat mat(texture.getHeight(), texture.getWidth(),
              channels == 4 ? CV_8UC4 : CV_8UC3);

  GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;

  texture.bind();
  glPixelStorei(GL_PACK_ALIGNMENT, 1);  // match cv::Mat's tight row packing
  glGetTexImage(GL_TEXTURE_2D, 0, format, GL_UNSIGNED_BYTE, mat.data);
  texture.unbind();

  if (flipVertically) {
    cv::flip(mat, mat, 0);
  }

  return Image(mat);
}

bool Image::save(const std::string& path) const {
  if (mat.empty()) {
    spdlog::error("Cannot save image, as it is empty");
    return false;
  }

  cv::Mat bgr;
  if (mat.channels() == 3) {
    cv::cvtColor(mat, bgr, cv::COLOR_RGB2BGR);
  } else if (mat.channels() == 4) {
    cv::cvtColor(mat, bgr, cv::COLOR_RGBA2BGRA);
  } else {
    bgr = mat;  // grayscale, nothing to convert
  }
  // append image.jpg if only directoty
  // if path is a directory, append image.jpg
  if (std::filesystem::is_directory(path)) {
    spdlog::info("Saving image: {}", path + "/image.jpg");
    return cv::imwrite(path + "/image.jpg", bgr);
  }
  // append .jpg if no extension
  if (std::filesystem::path(path).extension().empty()) {
    spdlog::info("Saving image: {}", path + ".jpg");
    return cv::imwrite(path + ".jpg", bgr);
  }
  spdlog::info("Saving image: {}", path);
  return cv::imwrite(path, bgr);
}
