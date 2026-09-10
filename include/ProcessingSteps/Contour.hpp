#pragma once

#include <Application/AppState.hpp>
#include <memory>
#include <opencv2/core/types.hpp>
#include <optional>
#include <vector>

#include "ProcessingStep.hpp"
class ContourStep : public IProcessingStep<std::vector<cv::Point>> {
 public:
  ContourStep() = default;
  ContourStep(const std::shared_ptr<const AppState> state);

  bool stateChanged() override;
  std::vector<cv::Point>& getResult() override;

  void process(const cv::Mat& input, const cv::Mat& labelMap, int k);

 private:
  std::shared_ptr<const AppState> state;
  std::vector<cv::Point> result;
  std::optional<ContourSettings> lastSettings;
};
