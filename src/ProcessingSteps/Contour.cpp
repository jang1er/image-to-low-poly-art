#include <ProcessingSteps/Contour.hpp>
#include <iostream>
#include <opencv2/imgproc.hpp>
#include <vector>

ContourStep::ContourStep(const std::shared_ptr<const AppState> state)
    : state(state) {}

bool ContourStep::stateChanged() {
  return isDirty || !lastSettings.has_value() ||
         state->contourSettings != lastSettings.value();
}

std::vector<cv::Point>& ContourStep::getResult() { return result; }

void ContourStep::process(const cv::Mat& input, const cv::Mat& labelMap,
                          int k) {
  result.clear();
  unsigned long sum = 0;
  unsigned long discarded = 0;
  unsigned long simplified = 0;
  for (int cluster = 0; cluster < k; ++cluster) {
    // Binary mask: 1 where pixel belongs to this cluster, 0 elsewhere
    cv::Mat mask = (labelMap == cluster);

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_NONE);

    for (auto& contour : contours) {
      sum += contour.size();

      // cull small contours (skip them)
      if (contour.size() < state->contourSettings.minContourSize) {
        discarded += contour.size();
        continue;
      }
      // Each contour is an independent closed polygon
      // RDP-simplify and collect its points separately
      std::vector<cv::Point> approxCurve;
      cv::approxPolyDP(contour, approxCurve, state->contourSettings.epsilon,
                       true);
      simplified += approxCurve.size();
      result.insert(result.end(), approxCurve.begin(), approxCurve.end());
    }
  }
  std::cout << "Contour summary: sum=" << sum << " discarded=" << discarded
            << " simplified=" << simplified << std::endl;
  lastSettings = state->contourSettings;
  isDirty = false;
}
