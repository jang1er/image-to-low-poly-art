#include "Geometric.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Geometric::getCenterOfTriangle", "[Utils][Geometric]") {
  using cv::Point;

  SECTION("finds the center of a right triangle at the origin") {
    const Point center =
        Geometric::getCenterOfTriangle(Point{0, 0}, Point{6, 0}, Point{0, 6});

    CHECK(center.x == 2);
    CHECK(center.y == 2);
  }

  SECTION("finds the center of a translated triangle") {
    const Point center =
        Geometric::getCenterOfTriangle(Point{1, 2}, Point{4, 8}, Point{7, 5});

    CHECK(center.x == 4);
    CHECK(center.y == 5);
  }

  SECTION("truncates fractional coordinates toward zero") {
    const Point center = Geometric::getCenterOfTriangle(
        Point{-2, 0}, Point{-1, 4}, Point{-1, 2});

    CHECK(center.x == -1);
    CHECK(center.y == 2);
  }
}
