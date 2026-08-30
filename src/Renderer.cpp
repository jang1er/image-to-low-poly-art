#include <glad/gl.h>

#include <Image/Image.hpp>
#include <Renderer.hpp>
#include <Utils/Timing.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/imgproc.hpp>

#include "spdlog/spdlog.h"

Renderer::Renderer(std::shared_ptr<const AppState> state)
    : state(std::move(state)),
      shader("assets/shaders/basic.vert", "assets/shaders/basic.frag") {
  image = Image(this->state->imagePath);
  const float aspectRatio = static_cast<float>(image.getWidth()) /
                            static_cast<float>(image.getHeight());
  texture = Texture(image);
  setupQuad(aspectRatio);
}

Renderer::~Renderer() {
  glDeleteVertexArrays(1, &VAO);
  glDeleteBuffers(1, &VBO);
  glDeleteBuffers(1, &EBO);
}

void Renderer::setupQuad(float aspectRatio) {
  const float halfHeight = 0.5f;
  const float halfWidth = halfHeight * aspectRatio;

  float vertices[] = {
      halfWidth,  halfHeight,  0.0f, 1.0f, 1.0f,  // top right
      halfWidth,  -halfHeight, 0.0f, 1.0f, 0.0f,  // bottom right
      -halfWidth, -halfHeight, 0.0f, 0.0f, 0.0f,  // bottom left
      -halfWidth, halfHeight,  0.0f, 0.0f, 1.0f,  // top left
  };

  unsigned int indices[] = {
      0, 1, 3,  // top right, bottom right, top left
      1, 2, 3,  // bottom right, bottom left, top left
  };

  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);

  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  glGenBuffers(1, &EBO);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                        (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  glBindVertexArray(0);
}

void Renderer::draw(const Camera& camera, int viewportWidth,
                    int viewportHeight) {
  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);

  const glm::mat4 projection = glm::perspective(
      glm::radians(45.0f),
      static_cast<float>(viewportWidth) / static_cast<float>(viewportHeight),
      0.1f, 100.0f);

  // set opencv seed
  cv::setRNGSeed(this->state->openCvSeed);

  // bilateral filter
  auto im = this->image.getMat();
  cv::Mat filtered;
  auto filterStart = std::chrono::high_resolution_clock::now();
  cv::bilateralFilter(im, filtered, state->preFilterKernelSize,
                      state->preFilterSigmaDepth, state->preFilterSigmaColor);
  auto filterTime = Timing::getElapsedMilliseconds(filterStart);
  spdlog::info("Filter time: {} ms", filterTime);
  filteredTexture = Texture(Image(filtered));

  // k-means clustering
  // Reshape to a flat list of pixels: (rows*cols, channels) with CV_32F
  auto clusterStart = std::chrono::high_resolution_clock::now();

  const int imageRows = filtered.rows;
  const int imageCols = filtered.cols;
  cv::Mat data;
  filtered.convertTo(data, CV_32F);
  data = data.reshape(1, imageRows * imageCols);  // each row = one pixel
  cv::TermCriteria criteria(cv::TermCriteria::EPS + cv::TermCriteria::MAX_ITER,
                            state->kMeansMaxIterations,
                            state->kMeansErrorThreshold);
  cv::setRNGSeed(this->state->openCvSeed);
  cv::Mat labels, centers;
  cv::kmeans(data, state->kMeansClusters, labels, criteria, 1,
             cv::KMEANS_RANDOM_CENTERS, centers);

  // Rebuild the image: for each pixel, write the quantized centroid color
  cv::Mat clustered(imageRows, imageCols, filtered.type());
  for (int i = 0; i < imageRows * imageCols; i++) {
    const int clusterIdx = labels.at<int>(i);
    const cv::Vec3f& center = centers.at<cv::Vec3f>(clusterIdx);
    clustered.at<cv::Vec3b>(i / imageCols, i % imageCols) =
        cv::Vec3b(static_cast<uchar>(center[0]), static_cast<uchar>(center[1]),
                  static_cast<uchar>(center[2]));
  }
  auto clusterTime = Timing::getElapsedMilliseconds(clusterStart);
  spdlog::info("Cluster time: {} ms", clusterTime);

  clusteredTexture = Texture(Image(clustered));

  // Ramer–Douglas–Peucker algorithm

  // delauny

  // generate interpolated textures and render to texture

  // select texture for display

  shader.use();
  glUniformMatrix4fv(glGetUniformLocation(shader.ID, "projection"), 1, GL_FALSE,
                     glm::value_ptr(projection));
  glUniformMatrix4fv(glGetUniformLocation(shader.ID, "view"), 1, GL_FALSE,
                     glm::value_ptr(camera.getViewMatrix()));

  // texture.bind();
  // filtereTexture.bind();
  bindSelectedTexture();
  glBindVertexArray(VAO);
  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void Renderer::bindSelectedTexture() {
  switch (state->textureStep) {
    case TextureStep::Original:
      texture.bind();
      break;
    case TextureStep::Filtered:
      filteredTexture.bind();
      break;
    case TextureStep::Clustered:
      clusteredTexture.bind();
      break;
    default:
      texture.bind();
      break;
  }
}
