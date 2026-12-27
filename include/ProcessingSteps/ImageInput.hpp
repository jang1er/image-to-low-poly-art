#pragma once

#include <memory>
#include <optional>

#include "AppState.hpp"
#include "Image.hpp"
#include "ProcessingStep.hpp"

class ImageInputStep : public IProcessingStep<Image> {
 public:
  ImageInputStep(std::shared_ptr<const AppState> state) : state(state) {}
  ~ImageInputStep() = default;

  void process();
  bool stateChanged() override;
  Image& getResult() override;

 private:
  Image image;
  std::shared_ptr<const AppState> state;
  std::optional<ImageInputSettings> lastState;
};
