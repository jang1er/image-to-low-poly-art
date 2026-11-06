#include <ProcessingSteps/TextureConversion.hpp>
#include <cstddef>
#include <opencv2/core/mat.hpp>

#include "Conversion.hpp"
#include "Geometric.hpp"
#include "Shader.hpp"
#include "Texture.hpp"
#include "spdlog/spdlog.h"

void TextureConversionStep::process(const std::vector<cv::Point>& vertices,
                                    const std::vector<std::size_t>& indices,
                                    const cv::Mat& labels,
                                    const cv::Mat& centroids,
                                    const unsigned int imageWidth,
                                    const unsigned int imageHeight) {
  std::vector<float> vboData;
  std::vector<float> colorData;
  // TDOD: convert color into own array for ssbo
  // TODO: compute average triangle color (if wanted) and bind it
  for (std::size_t i = 0; i + 2 < indices.size(); i += 3) {
    std::size_t i0 = indices[i];
    std::size_t i1 = indices[i + 1];
    std::size_t i2 = indices[i + 2];

    cv::Point p0 = vertices[i0];
    cv::Point p1 = vertices[i1];
    cv::Point p2 = vertices[i2];

    cv::Point center = Geometric::getCenterOfTriangle(p0, p1, p2);
    // get color from centroids
    const int label = labels.at<int>(center.y, center.x);
    const cv::Vec3f color = centroids.at<cv::Vec3f>(label);
    const glm::vec3 rgbColor = {color[0] / 255.0f, color[1] / 255.0f,
                                color[2] / 255.0f};

    for (const cv::Point& p : {p0, p1, p2}) {
      const glm::vec2 ndc =
          Conversion::Rendering::toNDC(p, imageWidth, imageHeight);
      vboData.push_back(ndc.x);
      vboData.push_back(ndc.y);
    }
      colorData.push_back(rgbColor.x);
      colorData.push_back(rgbColor.y);
      colorData.push_back(rgbColor.z);
  }

  // Create ssbo and fill with data
  GLuint colorSSBO;
  glCreateBuffers(1, &colorSSBO);
  glNamedBufferStorage(colorSSBO, sizeof(float) * colorData.size(), colorData.data(), GL_DYNAMIC_STORAGE_BIT);


  const unsigned int numVertices = vboData.size() / 2;
  // build vao and vbo
  unsigned int vao = 0;
  unsigned int vbo = 0;
  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);
  glGenBuffers(1, &vbo);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, vboData.size() * sizeof(float), vboData.data(),
               GL_STATIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

  glEnableVertexAttribArray(0);

  // dispatch render to into custom framebuffer
  GLuint framebuffer;
  glGenFramebuffers(1, &framebuffer);
  glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);

  GLuint framebufferTexture;
  glGenTextures(1, &framebufferTexture);
  glBindTexture(GL_TEXTURE_2D, framebufferTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, imageWidth * 4, imageHeight * 4, 0,
               GL_RGB, GL_UNSIGNED_BYTE, 0);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, framebufferTexture,
                       0);

  GLenum drawBuffers[1] = {GL_COLOR_ATTACHMENT0};
  glDrawBuffers(1, drawBuffers);

  if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
    spdlog::error("Framebuffer is not complete");
    glDeleteBuffers(1, &colorSSBO);
    glDeleteTextures(1, &framebufferTexture);
    glDeleteFramebuffers(1, &framebuffer);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return;
  }

  // bind framebuffer and draw
  const int textureWidth = imageWidth * 4;
  const int textureHeight = imageHeight * 4;
  glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
  glViewport(0, 0, textureWidth, textureHeight);
  glClear(GL_COLOR_BUFFER_BIT);
  // bind ssbo
  glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, colorSSBO);
  shader.use();

  glDrawArrays(GL_TRIANGLES, 0, numVertices);

  // create texture from framebuffer
  texture = Texture(framebufferTexture, textureWidth, textureHeight);

  // delete buffers
  glDeleteBuffers(1, &colorSSBO);
  glDeleteBuffers(1, &vbo);
  glDeleteVertexArrays(1, &vao);
  glDeleteFramebuffers(1, &framebuffer);

  // unbind custom framebuffer and restore viewport
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  int windowWidth, windowHeight;
  windowSizeCallback(windowWidth, windowHeight);
  glViewport(0, 0, windowWidth, windowHeight);
  isDirty = false;
}

unsigned int generateAverageColorForTriangle(unsigned int vao, Texture image) {
    // convert traingles to id mapped integer texture

    // create ssbo for values (triangle size * 4 [red, green, blue, triangle count])

    // sum up color values for triangles and write to ssbo in compute shader

    // compute shader dispatch to caolculate average

    // return ssbo for usage

}
