#include <ProcessingSteps/Triangulation.hpp>
#include <delaunator.hpp>
#include <glm/glm.hpp>
#include <unordered_set>

// Hash for cv::Point so it can live in an unordered_set for deduplication.
struct PointHash {
  std::size_t operator()(const cv::Point& p) const noexcept {
    // Cantor pairing on non-negative ints is unique; XOR shift works fine for
    // pixel coords which are always small positive integers.
    return std::hash<int>()(p.x) ^ (std::hash<int>()(p.y) << 16);
  }
};

struct PointEqual {
  bool operator()(const cv::Point& a, const cv::Point& b) const noexcept {
    return a.x == b.x && a.y == b.y;
  }
};

void TriangulationStep::process(const std::vector<cv::Point>& points,
                                int imageWidth, int imageHeight) {
  result.vertices.clear();
  result.triangles.clear();

  // --- 1. Deduplicate and collect vertices -----------------------------------
  // Use an unordered_set to reject duplicate pixel-exact points. Integer coords
  // make this exact with no epsilon needed.
  std::unordered_set<cv::Point, PointHash, PointEqual> seen;

  auto tryInsert = [&](cv::Point p) {
    if (seen.insert(p).second)  // .second = true if actually inserted
      result.vertices.push_back(p);
  };

  // Always include the four image corners so the triangulation covers the full
  // image rectangle, even if no contour runs to the edge.
  tryInsert({0, 0});
  tryInsert({imageWidth - 1, 0});
  tryInsert({0, imageHeight - 1});
  tryInsert({imageWidth - 1, imageHeight - 1});

  for (const auto& p : points) tryInsert(p);

  // --- 2. Build the flat double coord array Delaunator expects ---------------
  // Delaunator takes {x0, y0, x1, y1, ...} as doubles. int->double is lossless.
  std::vector<double> coords;
  coords.reserve(result.vertices.size() * 2);
  for (const auto& p : result.vertices) {
    coords.push_back(static_cast<double>(p.x));
    coords.push_back(static_cast<double>(p.y));
  }

  // --- 3. Triangulate --------------------------------------------------------
  delaunator::Delaunator d(coords);

  // d.triangles holds flat indices into coords (i.e. into result.vertices).
  // Every 3 consecutive indices form one triangle.
  result.triangles.assign(d.triangles.begin(), d.triangles.end());
  isDirty = false;
}
