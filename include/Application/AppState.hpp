#pragma once
#include <string>

enum TextureStep { Original, Filtered, Clustered, LowPoly };

struct BilateralFilterSettings {
  struct Defaults {
    static constexpr float preFilterSigmaColor = 20.0f;
    static constexpr float preFilterSigmaDepth = 40.0f;
    static constexpr unsigned int preFilterKernelSize = 2;
  };

  float preFilterSigmaColor = Defaults::preFilterSigmaColor;
  float preFilterSigmaDepth = Defaults::preFilterSigmaDepth;
  unsigned int preFilterKernelSize = Defaults::preFilterKernelSize;

  bool operator==(const BilateralFilterSettings&) const = default;
};

struct KMeansSettings {
  struct Defaults {
    static constexpr int kMeansClusters = 16;
    static constexpr int kMeansMaxIterations = 10;
    static constexpr float kMeansErrorThreshold = 1.0f;
  };

  int kMeansClusters = Defaults::kMeansClusters;
  int kMeansMaxIterations = Defaults::kMeansMaxIterations;
  float kMeansErrorThreshold = Defaults::kMeansErrorThreshold;

  bool operator==(const KMeansSettings&) const = default;
};

struct ContourSettings {
  struct Defaults {
    static constexpr float epsilon = 2.0f;
    static constexpr unsigned int minContourSize = 2;
  };

  float epsilon = Defaults::epsilon;
  unsigned int minContourSize = Defaults::minContourSize;

  bool operator==(const ContourSettings&) const = default;
};

struct LayoutState {
  struct Defaults {
    static constexpr float sidebarWidth = 0.25f;
    static constexpr float minSidebarWidth = 0.1f;
    static constexpr float maxSidebarWidth = 0.5f;
  };

  float sidebarWidth = Defaults::sidebarWidth;
  float minSidebarWidth = Defaults::minSidebarWidth;
  float maxSidebarWidth = Defaults::maxSidebarWidth;
};

// Plain data. Shared via shared_ptr<AppState> (mutable) or
// shared_ptr<const AppState> (read-only, e.g. pipeline).
struct AppState {
  std::string imagePath = "assets/images/bear_cub_cropped.jpg";
  TextureStep textureStep = TextureStep::Original;
  // opencv settings
  int openCvSeed = 12345;

  BilateralFilterSettings bilateralFilterSettings;
  KMeansSettings kMeansSettings;
  ContourSettings contourSettings;
  LayoutState layoutState;
};
