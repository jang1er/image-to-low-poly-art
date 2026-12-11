#pragma once
#include <string>

struct ImageInputState {
  struct Defaults {
    static constexpr std::string_view imagePath =
        "assets/images/bear_cub_cropped.jpg";
    static constexpr bool downsizeImage = false;
    static constexpr bool preserveAspectRatio = true;
    static constexpr int downsizeWidth = 1920;
    static constexpr int downsizeHeight = 1080;
  };
  std::string imagePath{Defaults::imagePath};
  bool downsizeImage{Defaults::downsizeImage};
  bool preserveAspectRatio{Defaults::preserveAspectRatio};
  int downsizeWith{Defaults::downsizeWidth};
  int downsizeHeight{Defaults::downsizeHeight};
  bool operator==(const ImageInputState&) const = default;
};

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

struct TextureConversionSettings {
  struct Defaults {
    static constexpr int textureWidth = 2048;
    static constexpr int textureHeight = 2048;
    static constexpr bool useAverageColor = true;
  };

  int textureWidth = Defaults::textureWidth;
  int textureHeight = Defaults::textureHeight;
  bool useAverageColor = Defaults::useAverageColor;

  bool operator==(const TextureConversionSettings&) const = default;
};

// Plain data. Shared via shared_ptr<AppState> (mutable) or
// shared_ptr<const AppState> (read-only, e.g. pipeline).
struct AppState {
  ImageInputState imageInputState;
  std::string workDir{"."};
  TextureStep textureStep = TextureStep::Original;
  // opencv settings
  int openCvSeed = 12345;

  BilateralFilterSettings bilateralFilterSettings;
  KMeansSettings kMeansSettings;
  ContourSettings contourSettings;
  LayoutState layoutState;
  TextureConversionSettings textureConversionSettings;

  std::string outputPath = "output";
};
