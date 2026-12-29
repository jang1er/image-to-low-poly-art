#include "Conversion.hpp"

#include <catch2/catch_test_macros.hpp>

#include "glm/ext/quaternion_geometric.hpp"
#include "opencv2/core/types.hpp"

TEST_CASE("Conversion::Texture", "[Utils]") {
  using namespace Conversion::Texture;
  SECTION("Convert channels to GL Format") {
    REQUIRE(channelsToGLFormat(1) == GL_RED);
    REQUIRE(channelsToGLFormat(2) == GL_RG);
    REQUIRE(channelsToGLFormat(3) == GL_RGB);
    REQUIRE(channelsToGLFormat(4) == GL_RGBA);
  }

  SECTION("Unknown channels are rejected") {
    REQUIRE_THROWS(channelsToGLFormat(5));
    REQUIRE_THROWS(channelsToGLFormat(0));
    REQUIRE_THROWS(channelsToGLFormat(-1));
  }
}

TEST_CASE("Conversion::Rendering", "[Utils]") {
  using namespace Conversion::Rendering;
  SECTION("Correct conversion to NDC coordinates") {
    const auto error = 0.005;
    const auto windowWidth =
        800 -
        1;  // pixels range from 0 to width - 1 => exactly the width as pixels
    const auto windowHeight = 600 - 1;
    const cv::Point middlePoint = cv::Point(windowWidth / 2, windowHeight / 2);
    const auto leftTop = cv::Point(0, windowHeight);
    const auto rightBottom = cv::Point(windowWidth, 0);

    REQUIRE(glm::length(toNDC(middlePoint, windowWidth, windowHeight) -
                        glm::vec2(0.0f, 0.0f)) < error);
    REQUIRE(glm::length(toNDC(leftTop, windowWidth, windowHeight) -
                        glm::vec2(-1.0f, 1.0f)) < error);
    REQUIRE(glm::length(toNDC(rightBottom, windowWidth, windowHeight) -
                        glm::vec2(1.0f, -1.0f)) < error);
  }

  SECTION("Correct Conversion to Float RGB") {
    const auto error = 0.01;
    const cv::Vec3b red = cv::Vec3b(255, 0, 0);
    const cv::Vec3b green = cv::Vec3b(0, 255, 0);
    const cv::Vec3b blue = cv::Vec3b(0, 0, 255);

    REQUIRE(glm::length(toFloatRGB(red) - glm::vec3(1.0f, 0.0f, 0.0f)) < error);
    REQUIRE(glm::length(toFloatRGB(green) - glm::vec3(0.0f, 1.0f, 0.0f)) <
            error);
    REQUIRE(glm::length(toFloatRGB(blue) - glm::vec3(0.0f, 0.0f, 1.0f)) <
            error);

    const cv::Vec3b white = cv::Vec3b(255, 255, 255);
    REQUIRE(glm::length(toFloatRGB(white) - glm::vec3(1.0f, 1.0f, 1.0f)) <
            error);

    const cv::Vec3b black = cv::Vec3b(0, 0, 0);
    REQUIRE(glm::length(toFloatRGB(black) - glm::vec3(0.0f, 0.0f, 0.0f)) <
            error);

    const cv::Vec3b gray = cv::Vec3b(128, 128, 128);
    REQUIRE(glm::length(toFloatRGB(gray) - glm::vec3(0.5f, 0.5f, 0.5f)) <
            error);

    const cv::Vec3b purple = cv::Vec3b(128, 0, 128);
    REQUIRE(glm::length(toFloatRGB(purple) - glm::vec3(0.5f, 0.0f, 0.5f)) <
            error);
  }

  SECTION("Conversion from BGR to Float RGB") {
    const auto error = 0.01;
    const cv::Vec3b red = cv::Vec3b(0, 0, 255);
    const cv::Vec3b green = cv::Vec3b(0, 255, 0);
    const cv::Vec3b blue = cv::Vec3b(255, 0, 0);
    REQUIRE(glm::length(BGRtoFloatRGB(red) - glm::vec3(1.0f, 0.0f, 0.0f)) <
            error);
    REQUIRE(glm::length(BGRtoFloatRGB(green) - glm::vec3(0.0f, 1.0f, 0.0f)) <
            error);
    REQUIRE(glm::length(BGRtoFloatRGB(blue) - glm::vec3(0.0f, 0.0f, 1.0f)) <
            error);

    const cv::Vec3b white = cv::Vec3b(255, 255, 255);
    REQUIRE(glm::length(BGRtoFloatRGB(white) - glm::vec3(1.0f, 1.0f, 1.0f)) <
            error);

    const cv::Vec3b black = cv::Vec3b(0, 0, 0);
    REQUIRE(glm::length(BGRtoFloatRGB(black) - glm::vec3(0.0f, 0.0f, 0.0f)) <
            error);

    const cv::Vec3b gray = cv::Vec3b(128, 128, 128);
    REQUIRE(glm::length(BGRtoFloatRGB(gray) - glm::vec3(0.5f, 0.5f, 0.5f)) <
            error);

    const cv::Vec3b purple = cv::Vec3b(128, 0, 128);
    REQUIRE(glm::length(BGRtoFloatRGB(purple) - glm::vec3(0.5f, 0.0f, 0.5f)) <
            error);
  }
}
