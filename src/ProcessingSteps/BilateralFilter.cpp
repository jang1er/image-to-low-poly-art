#include <ProcessingSteps/BilateralFilter.hpp>
#include <opencv2/imgproc.hpp>

BilateralFilterStep::BilateralFilterStep(std::shared_ptr<const AppState> state)
    : state(state) {}

bool BilateralFilterStep::stateChanged() {
  return isDirty || !lastSettings.has_value() ||
         state->bilateralFilterSettings != lastSettings.value();
}

void BilateralFilterStep::process(cv::Mat& image) {
  auto& settings = state->bilateralFilterSettings;
  cv::bilateralFilter(image, result, settings.preFilterKernelSize,
                      settings.preFilterSigmaDepth,
                      settings.preFilterSigmaColor);
  lastSettings = settings;  // snapshot — marks step as up-to-date
  isDirty = false;
}

cv::Mat& BilateralFilterStep::getResult() { return result; }
