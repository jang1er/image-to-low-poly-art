#pragma once
#include <glad/gl.h>

#include <array>
#include <cstddef>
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

enum class TextureSizePresets { FullHD, HD, WQHD, UHD, UHD8K, Custom, Count };

struct TextureSizePresetOption {
  TextureSizePresets value;
  const char* label;
  int width;
  int height;
};

inline constexpr std::array<TextureSizePresetOption,
                            static_cast<std::size_t>(TextureSizePresets::Count)>
    textureSizePresetOptions = {{
        {TextureSizePresets::FullHD, "Full HD", 1920, 1080},
        {TextureSizePresets::HD, "HD", 1280, 720},
        {TextureSizePresets::WQHD, "WQHD", 2560, 1440},
        {TextureSizePresets::UHD, "UHD / 4K", 3840, 2160},
        {TextureSizePresets::UHD8K, "UHD 8K", 7680, 4320},
        {TextureSizePresets::Custom, "Custom", 0, 0},
    }};

static_assert(
    [] {
      for (std::size_t i = 0; i < textureSizePresetOptions.size(); ++i) {
        if (static_cast<std::size_t>(textureSizePresetOptions[i].value) != i ||
            textureSizePresetOptions[i].label == nullptr) {
          return false;
        }
      }
      return true;
    }(),
    "Every texture size preset must have an option in enum order");

inline constexpr const TextureSizePresetOption* getTextureSizePresetOption(
    TextureSizePresets preset) {
  for (const auto& option : textureSizePresetOptions) {
    if (option.value == preset) return &option;
  }
  return nullptr;
}

inline constexpr const char* textureSizePresetName(TextureSizePresets preset) {
  const auto* option = getTextureSizePresetOption(preset);
  return option ? option->label : "Unknown";
}

inline cv::Size getTextureSize(TextureSizePresets preset) {
  const auto* option = getTextureSizePresetOption(preset);
  return option ? cv::Size{option->width, option->height} : cv::Size{};
}

inline cv::Size resize(cv::Size size, cv::Size targetSize,
                       bool preserveAspectRatio = true) {
  if (size.width <= 0 || size.height <= 0) {
    return targetSize;
  }

  const double scaleX = static_cast<double>(targetSize.width) / size.width;
  const double scaleY = static_cast<double>(targetSize.height) / size.height;

  // The axis with the biggest difference to the target is the one with the
  // smaller scale, so using it keeps the result inside the target.
  const double scale = std::min(scaleX, scaleY);
  const auto scalerX = preserveAspectRatio ? scale : scaleX;
  const auto scalerY = preserveAspectRatio ? scale : scaleY;

  return {std::max(1, static_cast<int>(std::round(size.width * scalerX))),
          std::max(1, static_cast<int>(std::round(size.height * scalerY)))};
}
}  // namespace Dimensions

}  // namespace Conversion
