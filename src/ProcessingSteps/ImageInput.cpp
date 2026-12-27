#include "ImageInput.hpp"

#include "opencv2/core/mat.hpp"
#include "opencv2/core/types.hpp"
#include "opencv2/imgproc.hpp"
#include "spdlog/spdlog.h"

void ImageInputStep::process() {
  // todo check that file actually exists
  image = Image(state->imageInputState.imagePath);
  state->imageInputState.sourceImageSize =
      image.getMat().empty() ? cv::Size{}
                             : cv::Size(image.getWidth(), image.getHeight());

  const cv::Size outputSize = state->imageInputState.outputSize();
  if (!image.getMat().empty() &&
      outputSize != state->imageInputState.sourceImageSize) {
    cv::Mat resized;
    spdlog::info("ImageInputStep: resizing image from {}x{} to {}x{}",
                 image.getWidth(), image.getHeight(), outputSize.width,
                 outputSize.height);
    cv::resize(image.getMat(), resized, outputSize);
    image = Image(resized);
  }

  state->imageInputState.pipelineImageSize =
      image.getMat().empty() ? cv::Size{}
                             : cv::Size(image.getWidth(), image.getHeight());
  lastState = state->imageInputState;
  isDirty = false;
}

bool ImageInputStep::stateChanged() {
  return isDirty || !lastState.has_value() ||
         state->imageInputState != lastState.value();
}

Image& ImageInputStep::getResult() { return image; }
