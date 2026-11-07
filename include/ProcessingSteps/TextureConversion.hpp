#pragma once

#include <Rendering/Texture.hpp>
#include <cstddef>
#include <memory>
#include <opencv2/core/types.hpp>
#include <optional>

#include "Application/AppState.hpp"
#include "ProcessingStep.hpp"
#include "Rendering/Shader.hpp"
class TextureConversionStep : public IProcessingStep<Texture> {
 public:
  TextureConversionStep() = delete;
  TextureConversionStep(const TextureConversionStep&) = delete;
  TextureConversionStep& operator=(const TextureConversionStep&) = delete;
  TextureConversionStep(
      std::shared_ptr<const AppState> state,
      const std::function<void(int&, int&)>& windowSizeCallback)
      : state(state),
        windowSizeCallback(windowSizeCallback),
        shader("assets/shaders/texture_gen.vert",
               "assets/shaders/texture_gen.frag") {}

  bool stateChanged() override;

  void process(const std::vector<cv::Point>& vertices,
               const std::vector<std::size_t>& indices, const cv::Mat& labels,
               const cv::Mat& centroids, const Texture& texture);

  Texture& getResult() override { return texture; }

 private:
  std::shared_ptr<const AppState> state;
  std::function<void(int&, int&)> windowSizeCallback;
  std::optional<TextureConversionSettings> lastSettings;
  Shader shader;

  Texture texture;
};
