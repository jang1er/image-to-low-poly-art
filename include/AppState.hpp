#pragma once

#include <string>

enum TextureStep { Original, Filtered, Clustered, LowPoly };

// Plain data. Shared via shared_ptr<AppState> (mutable) or
// shared_ptr<const AppState> (read-only, e.g. pipeline).
// Add fields here as pipeline configuration grows.
struct AppState {
  std::string imagePath = "assets/images/bear_cub_cropped.jpg";
  TextureStep textureStep = TextureStep::Original;
  // opencv settings
  int openCvSeed = 12345;
  // bilateral filter parameters
  float preFilterSigmaColor = 20.0f;
  float preFilterSigmaDepth = 40.0f;
  unsigned int preFilterKernelSize = 2;
  // k-means clustering parameters
  int kMeansClusters = 6;
  int kMeansMaxIterations = 10;
  float kMeansErrorThreshold = 1.0f;

  // Future pipeline knobs go here, e.g.:
  // int   kMeansClusters = 8;
  // float preFilterSigma = 1.0f;
  // float exportScale    = 2.0f;
};
