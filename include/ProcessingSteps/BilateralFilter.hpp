#pragma once

#include <Application/AppState.hpp>
#include <memory>
#include <opencv2/core.hpp>
#include <optional>

#include "ProcessingStep.hpp"

class BilateralFilterStep : public IProcessingStep<cv::Mat> {
 public:
  BilateralFilterStep() = default;
  BilateralFilterStep(std::shared_ptr<const AppState> state);
  bool stateChanged() override;
  cv::Mat& getResult() override;

  void process(cv::Mat& image);

 private:
  std::shared_ptr<const AppState> state;
  std::optional<BilateralFilterSettings> lastSettings;
  cv::Mat result;
};
