#include "ImageInput.hpp"

#include "Utils/Conversion.hpp"
#include "opencv2/core/mat.hpp"
#include "opencv2/core/types.hpp"
#include "opencv2/imgproc.hpp"
#include "spdlog/spdlog.h"

void ImageInputStep::process() {
  // todo check that file actually exists
  image = Image(state->imageInputState.imagePath);
  if (state->imageInputState.downsizeImage) {
    // check if image needs to be downsized
    if (image.getWidth() > state->imageInputState.downsizeWith ||
        image.getHeight() > state->imageInputState.downsizeHeight) {
      auto targetSize = cv::Size(state->imageInputState.downsizeWith,
                                 state->imageInputState.downsizeHeight);
      auto imageSize = cv::Size(image.getWidth(), image.getHeight());
      auto resize = Conversion::Dimensions::resize(
          imageSize, targetSize, state->imageInputState.preserveAspectRatio);
      cv::Mat resized;
      spdlog::info("ImageInputStep: resizing image from {}x{} to {}x{}",
                   image.getWidth(), image.getHeight(), resize.width,
                   resize.height);
      cv::resize(image.getMat(), resized, resize);
      image = Image(resized);
    }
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
