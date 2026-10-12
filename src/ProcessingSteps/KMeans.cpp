#include <ProcessingSteps/KMeans.hpp>
#include <memory>
#include <opencv2/core.hpp>

#include "AppState.hpp"

KMeansStep::KMeansStep(std::shared_ptr<const AppState> state) : state(state) {}

bool KMeansStep::stateChanged() {
  return isDirty || !lastSettings.has_value() ||
         state->kMeansSettings != lastSettings;
}

void KMeansStep::process(cv::Mat& image) {
  auto& settings = state->kMeansSettings;

  const int imageRows = image.rows;
  const int imageCols = image.cols;
  cv::Mat data;
  image.convertTo(data, CV_32F);
  data = data.reshape(1, imageRows * imageCols);  // each row = one pixel
  cv::TermCriteria criteria(cv::TermCriteria::EPS + cv::TermCriteria::MAX_ITER,
                            settings.kMeansMaxIterations,
                            settings.kMeansErrorThreshold);
  cv::Mat labels, centroids;
  cv::kmeans(data, settings.kMeansClusters, labels, criteria, 1,
             cv::KMEANS_RANDOM_CENTERS, centroids);

  // Rebuild the image: for each pixel, write the quantized centroid color
  cv::Mat clusteredImage = cv::Mat(imageRows, imageCols, image.type());
  for (int i = 0; i < imageRows * imageCols; i++) {
    const int clusterIdx = labels.at<int>(i);
    const cv::Vec3f& center = centroids.at<cv::Vec3f>(clusterIdx);
    clusteredImage.at<cv::Vec3b>(i / imageCols, i % imageCols) =
        cv::Vec3b(static_cast<uchar>(center[0]), static_cast<uchar>(center[1]),
                  static_cast<uchar>(center[2]));
  }
  cv::Mat labelImage = labels.reshape(1, imageRows);
  lastSettings = settings;
  result = {clusteredImage, labelImage, centroids};
  isDirty = false;
}

KMeansReturn& KMeansStep::getResult() { return result; }
