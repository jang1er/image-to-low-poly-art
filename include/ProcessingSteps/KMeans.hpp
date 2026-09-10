#pragma once

#include <ProcessingStep.hpp>
#include <memory>
#include <opencv2/core/mat.hpp>
#include <optional>

#include "Application/AppState.hpp"

struct KMeansReturn {
  cv::Mat clusteredImage;
  cv::Mat labelMap;
  cv::Mat centroids;
};

class KMeansStep : public IProcessingStep<KMeansReturn> {
 public:
  KMeansStep(std::shared_ptr<const AppState> state);

  bool stateChanged() override;
  KMeansReturn& getResult() override;
  void process(cv::Mat& image);

 private:
  std::shared_ptr<const AppState> state;
  std::optional<KMeansSettings> lastSettings;
  KMeansReturn result;
};
