#include <glad/gl.h>

#include <Image/Image.hpp>
#include <Renderer.hpp>
#include <Utils/Timing.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/imgproc.hpp>

#include "ImageInput.hpp"
#include "spdlog/spdlog.h"

Renderer::Renderer(std::shared_ptr<const AppState> state,
                   std::function<void(int&, int&)> windowSizeCallback)
    : state(std::move(state)),
      windowSizeCallback(std::move(windowSizeCallback)),
      shader("assets/shaders/basic.vert", "assets/shaders/basic.frag"),
      imageInputStep(this->state),
      bilateralFilter(this->state),
      kMeansStep(this->state),
      contourStep(this->state),
      triangulationStep(this->state),
      textureConversionStep(this->state, this->windowSizeCallback) {}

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
  // delete existing buffers (if we need to regenerate)
  if (VAO != 0) {
    glDeleteVertexArrays(1, &VAO);
    VAO = 0;
  }
  if (VBO != 0) {
    glDeleteBuffers(1, &VBO);
    VBO = 0;
  }
  if (EBO != 0) {
    glDeleteBuffers(1, &EBO);
    EBO = 0;
  }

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

  // process pipeline
  processPipeline(camera, viewportWidth, viewportHeight);

  auto renderStart = std::chrono::high_resolution_clock::now();
  shader.use();
  glUniformMatrix4fv(glGetUniformLocation(shader.ID, "projection"), 1, GL_FALSE,
                     glm::value_ptr(projection));
  glUniformMatrix4fv(glGetUniformLocation(shader.ID, "view"), 1, GL_FALSE,
                     glm::value_ptr(camera.getViewMatrix()));
  bindSelectedTexture();
  glBindVertexArray(VAO);
  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
  auto renderTime = Timing::getElapsedMilliseconds(renderStart);
  // spdlog::info("Render time: {} ms", renderTime);
}

enum class Step {
  Image,
  BilateralFilter,
  KMeans,
  Contour,
  Triangulation,
  TextureConversion
};

void Renderer::processPipeline(const Camera& camera, int viewportWidth,
                               int viewportHeight) {
  auto markDirty = [&](Step step) {
    switch (step) {
      case Step::Image:
        imageInputStep.markDirty();
        [[fallthrough]];
      case Step::BilateralFilter:
        bilateralFilter.markDirty();
        [[fallthrough]];
      case Step::KMeans:
        kMeansStep.markDirty();
        [[fallthrough]];
      case Step::Contour:
        contourStep.markDirty();
        [[fallthrough]];
      case Step::Triangulation:
        triangulationStep.markDirty();
        [[fallthrough]];
      case Step::TextureConversion:
        textureConversionStep.markDirty();
    }
  };
  bool stateChanged = false;

  stateChanged |= imageInputStep.stateChanged();
  if (stateChanged) {
    imageInputStep.process();
    image = imageInputStep.getResult();
    // spdlog::info("Image loaded. Width: {}, Height: {}", image.getWidth(),
    //             image.getHeight());
    if (image.getMat().empty()) {
      spdlog::warn("Pipeline stopped: image could not be decoded: {}",
                   this->state->imageInputState.imagePath);
      return;
    }
    const float aspectRatio = static_cast<float>(image.getWidth()) /
                              static_cast<float>(image.getHeight());
    texture = Texture(image);
    setupQuad(aspectRatio);
  }

  if (this->state->textureStep == TextureStep::Original) {
    // mark if we need to process the bilateral filter with the new image
    if (stateChanged) markDirty(Step::BilateralFilter);
    return;  // if original texture is selected, skip pipeline
  }
  // bilateral filter
  auto im = this->image.getMat();
  auto filterStart = std::chrono::high_resolution_clock::now();
  stateChanged |= bilateralFilter.stateChanged();
  if (stateChanged) {
    bilateralFilter.process(im);  // process changed state
  }
  cv::Mat filtered = bilateralFilter.getResult();
  auto filterTime = Timing::getElapsedMilliseconds(filterStart);
  // spdlog::info("Filter time: {} ms", filterTime);
  if (stateChanged) filteredTexture = Texture(Image(filtered));

  // k-means clustering
  if (this->state->textureStep == TextureStep::Filtered) {
    if (stateChanged) markDirty(Step::KMeans);
    return;
  }
  auto clusterStart = std::chrono::high_resolution_clock::now();
  stateChanged |= kMeansStep.stateChanged();
  if (stateChanged) {
    kMeansStep.process(filtered);  // process changed state
  }
  auto clusterResult = kMeansStep.getResult();
  cv::Mat clustered = clusterResult.clusteredImage;
  auto clusterTime = Timing::getElapsedMilliseconds(clusterStart);
  // spdlog::info("Cluster time: {} ms", clusterTime);

  if (stateChanged) clusteredTexture = Texture(Image(clustered));

  // Contour extraction and Ramer–Douglas–Peucker algorithm
  if (this->state->textureStep == TextureStep::Clustered) {
    if (stateChanged) markDirty(Step::Contour);
    return;
  }
  auto contourStart = std::chrono::high_resolution_clock::now();
  stateChanged |= contourStep.stateChanged();
  if (stateChanged) {
    contourStep.process(
        clustered, clusterResult.labelMap,
        state->kMeansSettings.kMeansClusters);  // process changed state
  }
  auto contourResult = contourStep.getResult();
  auto contourTime = Timing::getElapsedMilliseconds(contourStart);
  // spdlog::info("Contour time: {} ms", contourTime);

  // delauny
  auto triangulationStart = std::chrono::high_resolution_clock::now();
  stateChanged |= triangulationStep.stateChanged();
  if (stateChanged) {
    triangulationStep.process(contourResult, image.getWidth(),
                              image.getHeight());  // process changed state
  }
  auto triangulationResult = triangulationStep.getResult();
  auto triangulationTime = Timing::getElapsedMilliseconds(triangulationStart);
  // spdlog::info("Triangulation time: {} ms", triangulationTime);

  // generate interpolated textures and render to texture
  auto textureConversionStart = std::chrono::high_resolution_clock::now();
  stateChanged |= textureConversionStep.stateChanged();
  if (stateChanged) {
    textureConversionStep.process(
        triangulationResult.vertices, triangulationResult.triangles,
        clusterResult.labelMap, clusterResult.centroids,
        texture);  // process changed state
  }
  if (stateChanged) lowpolyTexture = textureConversionStep.getResult();
  auto textureConversionTime =
      Timing::getElapsedMilliseconds(textureConversionStart);
  // spdlog::info("Texture conversion time: {} ms", textureConversionTime);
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
    case TextureStep::LowPoly:
      lowpolyTexture.bind();
      break;
    default:
      texture.bind();
      break;
  }
}

void Renderer::saveImage(const std::string& path) const {
  if (lowpolyTexture.getID() == 0) {
    spdlog::error("Cannot save image: lowpoly texture is empty");
    return;
  }
  const auto& lowPolyImage = Image::fromTexture(lowpolyTexture);
  lowPolyImage.save(path);
}
