#include "ImageInput.hpp"

void ImageInputStep::process() {
  // todo check that file actually exists
  image = Image(state->imageInputState.imagePath);
  lastState = state->imageInputState;
  isDirty = false;
}

bool ImageInputStep::stateChanged() {
  return isDirty || !lastState.has_value() ||
         state->imageInputState != lastState.value();
}

Image& ImageInputStep::getResult() { return image; }
