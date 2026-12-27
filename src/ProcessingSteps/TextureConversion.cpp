#include <ProcessingSteps/TextureConversion.hpp>
#include <cstddef>
#include <opencv2/core/mat.hpp>

#include "ComputeShader.hpp"
#include "Conversion.hpp"
#include "Geometric.hpp"
#include "Shader.hpp"
#include "Texture.hpp"
#include "spdlog/spdlog.h"

unsigned int generateAverageColorForTriangle(unsigned int vao,
                                             unsigned int triangleCount,
                                             Texture image,
                                             unsigned int textureWidth,
                                             unsigned int textureHeight);

bool TextureConversionStep::stateChanged() {
  return isDirty || !lastSettings.has_value() ||
         state->textureConversionSettings != lastSettings.value();
}

void TextureConversionStep::process(const std::vector<cv::Point>& vertices,
                                    const std::vector<std::size_t>& indices,
                                    const cv::Mat& labels,
                                    const cv::Mat& centroids,
                                    const Texture& inputTexture) {
  std::vector<float> vboData;
  std::vector<float> colorData;
  const unsigned int imageWidth = inputTexture.getWidth();
  const unsigned int imageHeight = inputTexture.getHeight();
  const auto resized = state->textureConversionSettings.outputSize(
      cv::Size(imageWidth, imageHeight));
  const unsigned int textureWidth = resized.width;
  const unsigned int textureHeight = resized.height;
  spdlog::info("Resized texture to {}x{}", textureWidth, textureHeight);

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
  glNamedBufferStorage(colorSSBO, sizeof(float) * colorData.size(),
                       colorData.data(), GL_DYNAMIC_STORAGE_BIT);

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

  auto averageColorSSBO = generateAverageColorForTriangle(
      vao, numVertices / 3, inputTexture, textureWidth, textureHeight);
  // dispatch render to into custom framebuffer
  GLuint framebuffer;
  glGenFramebuffers(1, &framebuffer);
  glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);

  GLuint framebufferTexture;
  glGenTextures(1, &framebufferTexture);
  glBindTexture(GL_TEXTURE_2D, framebufferTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, textureWidth, textureHeight, 0, GL_RGB,
               GL_UNSIGNED_BYTE, 0);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, framebufferTexture,
                       0);

  GLenum drawBuffers[1] = {GL_COLOR_ATTACHMENT0};
  glDrawBuffers(1, drawBuffers);

  if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
    spdlog::error("Framebuffer is not complete");
    glDeleteBuffers(1, &colorSSBO);
    glDeleteBuffers(1, &averageColorSSBO);
    glDeleteTextures(1, &framebufferTexture);
    glDeleteFramebuffers(1, &framebuffer);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    lastSettings = state->textureConversionSettings;
    return;
  }

  // bind framebuffer and draw

  glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
  glViewport(0, 0, textureWidth, textureHeight);
  glClear(GL_COLOR_BUFFER_BIT);
  // bind ssbo
  glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1,
                   state->textureConversionSettings.useAverageColor
                       ? averageColorSSBO
                       : colorSSBO);
  shader.use();
  glBindVertexArray(vao);

  glDrawArrays(GL_TRIANGLES, 0, numVertices);

  // create texture from framebuffer
  texture = Texture(framebufferTexture, textureWidth, textureHeight);

  // delete buffers
  glDeleteBuffers(1, &colorSSBO);
  glDeleteBuffers(1, &averageColorSSBO);
  glDeleteBuffers(1, &vbo);
  glDeleteVertexArrays(1, &vao);
  glDeleteFramebuffers(1, &framebuffer);

  // unbind custom framebuffer and restore viewport
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  int windowWidth, windowHeight;
  windowSizeCallback(windowWidth, windowHeight);
  glViewport(0, 0, windowWidth, windowHeight);
  isDirty = false;
  lastSettings = state->textureConversionSettings;
}

unsigned int generateAverageColorForTriangle(unsigned int vao,
                                             unsigned int triangleCount,
                                             Texture image,
                                             unsigned int textureWidth,
                                             unsigned int textureHeight) {
  if (triangleCount == 0 || image.getID() == 0 || textureWidth == 0 ||
      textureHeight == 0) {
    return 0;
  }

  auto idShader =
      Shader("assets/shaders/frag_id.vert", "assets/shaders/frag_id.frag");
  auto accumShader = ComputeShader("assets/shaders/accumulate.glsl");
  auto averageShader = ComputeShader("assets/shaders/average.glsl");
  idShader.use();
  glBindVertexArray(vao);

  // Allocate the ID texture; the integer framebuffer clear initializes it
  // below.
  unsigned int idTexture;
  glGenTextures(1, &idTexture);
  glBindTexture(GL_TEXTURE_2D, idTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_R32UI, textureWidth, textureHeight, 0,
               GL_RED_INTEGER, GL_UNSIGNED_INT, nullptr);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glBindTexture(GL_TEXTURE_2D, 0);

  GLuint framebuffer;
  glGenFramebuffers(1, &framebuffer);
  glBindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
  glFramebufferTexture(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, idTexture, 0);

  // convert traingles to id mapped integer texture
  GLenum drawBuffers[1] = {GL_COLOR_ATTACHMENT0};
  glDrawBuffers(1, drawBuffers);

  if (glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER) !=
      GL_FRAMEBUFFER_COMPLETE) {
    spdlog::error("Triangle ID framebuffer is not complete");
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glBindVertexArray(0);
    glUseProgram(0);
    glDeleteFramebuffers(1, &framebuffer);
    glDeleteTextures(1, &idTexture);
    return 0;
  }

  glViewport(0, 0, textureWidth, textureHeight);
  const GLuint zero[4] = {0, 0, 0, 0};
  glClearBufferuiv(GL_COLOR, 0, zero);
  glDrawArrays(GL_TRIANGLES, 0, triangleCount * 3);
  glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);

  // Each triangle stores unsigned integer sums for R, G, B and a pixel count.
  GLuint accummSSBO;
  glCreateBuffers(1, &accummSSBO);
  glNamedBufferStorage(
      accummSSBO, static_cast<GLsizeiptr>(triangleCount) * 4 * sizeof(GLuint),
      nullptr, 0);
  glClearNamedBufferData(accummSSBO, GL_RGBA32UI, GL_RGBA_INTEGER,
                         GL_UNSIGNED_INT, zero);

  glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, accummSSBO);
  glBindTextureUnit(0, idTexture);
  glBindTextureUnit(1, image.getID());

  accumShader.use();
  const GLuint groupsX = (textureWidth + 15u) / 16u;
  const GLuint groupsY = (textureHeight + 15u) / 16u;
  glDispatchCompute(groupsX, groupsY, 1);
  glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);

  GLuint colorSSBO;
  glCreateBuffers(1, &colorSSBO);
  glNamedBufferStorage(
      colorSSBO, static_cast<GLsizeiptr>(triangleCount) * 3 * sizeof(float),
      nullptr, 0);
  glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, colorSSBO);

  averageShader.use();
  averageShader.setUnsignedInt("numTriangles", triangleCount);
  glDispatchCompute((triangleCount + 63u) / 64u, 1, 1);
  glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);

  glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, 0);
  glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, 0);
  glBindTextureUnit(0, 0);
  glBindTextureUnit(1, 0);
  glUseProgram(0);
  glDeleteBuffers(1, &accummSSBO);
  glDeleteFramebuffers(1, &framebuffer);
  glDeleteTextures(1, &idTexture);

  // The caller owns the RGB buffer and sets the viewport before its next draw.
  return colorSSBO;
}
