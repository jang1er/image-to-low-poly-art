#pragma once
#include <glad/gl.h>

#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>

#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"
namespace Conversion {

namespace Texture {
inline unsigned int channelsToGLFormat(int channels) {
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
}  // namespace Texture

namespace Rendering {

inline glm::vec2 toNDC(cv::Point p, int imageWidth, int imageHeight) {
  const float W = static_cast<float>(imageWidth - 1);
  const float H = static_cast<float>(imageHeight - 1);
  return {
      (static_cast<float>(p.x) / W) * 2.0f - 1.0f,
      ((static_cast<float>(p.y) / H) * 2.0f - 1.0f),
  };
}

inline glm::vec3 toFloatRGB(cv::Vec3b color) {
  return {static_cast<float>(color[0]) / 255.0f,
          static_cast<float>(color[1]) / 255.0f,
          static_cast<float>(color[2]) / 255.0f};
}

inline glm::vec3 BGRtoFloatRGB(cv::Vec3b color) {
  return toFloatRGB({color[2], color[1], color[0]});
}

}  // namespace Rendering

namespace Dimensions {
inline cv::Size resize(cv::Size size, cv::Size targetSize,
                       bool preserveAspectRatio = true) {
  if (!preserveAspectRatio || size.width <= 0 || size.height <= 0) {
    return targetSize;
  }

  const double scaleX = static_cast<double>(targetSize.width) / size.width;
  const double scaleY = static_cast<double>(targetSize.height) / size.height;

  // The axis with the biggest difference to the target is the one with the
  // smaller scale, so using it keeps the result inside the target.
  const double scale = std::min(scaleX, scaleY);

  return {std::max(1, static_cast<int>(std::round(size.width * scale))),
          std::max(1, static_cast<int>(std::round(size.height * scale)))};
}
}  // namespace Dimensions

}  // namespace Conversion
