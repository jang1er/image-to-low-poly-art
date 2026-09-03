#pragma once

#include <AppState.hpp>
#include <ProcessingStep.hpp>
#include <memory>
#include <opencv2/core/mat.hpp>
#include <optional>

class KMeansStep : public IProcessingStep<cv::Mat> {
 public:
  KMeansStep(std::shared_ptr<const AppState> state);

  bool stateChanged() override;
  cv::Mat& getResult() override;
  void process(cv::Mat& image);

 private:
  std::shared_ptr<const AppState> state;
  std::optional<KMeansSettings> lastSettings;
  cv::Mat result;
};
