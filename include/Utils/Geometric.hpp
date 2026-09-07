#pragma once
#include <opencv4/opencv2/core/types.hpp>
namespace Geometric {
using cv::Point;
inline Point getCenterOfTriangle(const Point& a, const Point& b,
                                 const Point& c) {
  return (a + b + c) / 3;
}
}  // namespace Geometric
