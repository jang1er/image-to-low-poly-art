#include <ProcessingSteps/TextureConversion.hpp>
#include <cstddef>
#include <iostream>
#include <opencv2/core/mat.hpp>

#include "Conversion.hpp"
#include "Geometric.hpp"
#include "spdlog/spdlog.h"

void TextureConversionStep::process(const std::vector<cv::Point>& vertices,
                                    const std::vector<std::size_t>& indices,
                                    const cv::Mat& labels,
                                    const cv::Mat& centroids,
                                    const unsigned int imageWidth,
                                    const unsigned int imageHeight) {
  std::vector<float> vboData;
  for (std::size_t i = 0; i + 2 < indices.size(); i += 3) {
    std::size_t i0 = indices[i];
    std::size_t i1 = indices[i + 1];
    std::size_t i2 = indices[i + 2];

    cv::Point p0 = vertices[i0];
    cv::Point p1 = vertices[i1];
    cv::Point p2 = vertices[i2];

    cv::Point center = Geometric::getCenterOfTriangle(p0, p1, p2);
    // get color from centroids
    const int label = labels.at<int>(center.x, center.y);
    const cv::Vec3b color = centroids.at<cv::Vec3b>(label);
    const glm::vec3 rgbColor = Conversion::Rendering::BGRtoFloatRGB(color);

    for (const cv::Point& p : {p0, p1, p2}) {
      const glm::vec2 ndc =
          Conversion::Rendering::toNDC(p, imageWidth, imageHeight);
      vboData.push_back(ndc.x);
      vboData.push_back(ndc.y);
      vboData.push_back(rgbColor.x);
      vboData.push_back(rgbColor.y);
      vboData.push_back(rgbColor.z);
    }
  }

  const unsigned int numVertices = vboData.size() / 5;
  spdlog::info("numVertices: {}", numVertices);
  // build vao and vbo
  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);
  glGenBuffers(1, &vbo);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, vboData.size() * sizeof(float), vboData.data(),
               GL_STATIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                        (void*)(2 * sizeof(float)));
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);

  // dispatch render to into custom framebuffer

  // extract texture from framebuffer

  // delete buffers
  glDeleteBuffers(1, &vbo);
  glDeleteVertexArrays(1, &vao);
}
