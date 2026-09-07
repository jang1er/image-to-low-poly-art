#pragma once

#include <cstddef>
#include <memory>
#include <opencv2/core/types.hpp>

#include "AppState.hpp"
#include "ProcessingStep.hpp"
#include "Texture.hpp"
class TextureConversionStep : public IProcessingStep<Texture> {
 public:
  TextureConversionStep() = default;
  TextureConversionStep(std::shared_ptr<const AppState> state,
                        std::function<void(int&, int&)> windowSizeCallback)
      : state(state), windowSizeCallback(windowSizeCallback) {}

  bool stateChanged() override { return false; }

  void process(const std::vector<cv::Point>& vertices,
               const std::vector<std::size_t>& indices, const cv::Mat& labels,
               const cv::Mat& centroids, const unsigned int imageWidth,
               const unsigned int imageHeight);

  Texture& getResult() override { return texture; }

 private:
  std::shared_ptr<const AppState> state;
  std::function<void(int&, int&)> windowSizeCallback;

  Texture texture;
  unsigned int vao;
  unsigned int vbo;
};
