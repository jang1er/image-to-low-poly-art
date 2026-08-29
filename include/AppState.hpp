#pragma once

#include <string>

// Plain data. Shared via shared_ptr<AppState> (mutable) or
// shared_ptr<const AppState> (read-only, e.g. pipeline).
// Add fields here as pipeline configuration grows.
struct AppState {
  std::string imagePath = "assets/images/bear_cub_cropped.jpg";

  // Future pipeline knobs go here, e.g.:
  // int   kMeansClusters = 8;
  // float preFilterSigma = 1.0f;
  // float exportScale    = 2.0f;
};
