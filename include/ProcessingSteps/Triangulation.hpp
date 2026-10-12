#pragma once

#include <glm/glm.hpp>
#include <memory>
#include <opencv2/core/types.hpp>
#include <vector>

#include "Application/AppState.hpp"
#include "ProcessingStep.hpp"

// Output of the triangulation step.
// vertices:  deduplicated input points (integer pixel coords)
// triangles: indices into vertices, 3 per triangle (CCW winding from
// delaunator)
struct TriangulationResult {
  std::vector<cv::Point> vertices;
  std::vector<std::size_t> triangles;  // size = nTriangles * 3
};

class TriangulationStep : public IProcessingStep<TriangulationResult> {
 public:
  TriangulationStep() = default;
  TriangulationStep(std::shared_ptr<const AppState> state) : state(state) {}

  bool stateChanged() override {
    return isDirty;
  }  // driven by upstream dirty flag

  // points:      contour vertices (may contain duplicates)
  // imageWidth / imageHeight: used to add corner seeds so the triangulation
  //                           covers the full image rectangle
  void process(const std::vector<cv::Point>& points, int imageWidth,
               int imageHeight);

  TriangulationResult& getResult() override { return result; }

 private:
  std::shared_ptr<const AppState> state;
  TriangulationResult result;
};
