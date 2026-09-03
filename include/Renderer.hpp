#pragma once

#include <AppState.hpp>
#include <Camera.hpp>
#include <Shader.hpp>
#include <Texture.hpp>
#include <memory>

#include "BilateralFilter.hpp"
#include "KMeans.hpp"

class Renderer {
 public:
  explicit Renderer(std::shared_ptr<const AppState> state);
  ~Renderer();

  Renderer(const Renderer&) = delete;
  Renderer& operator=(const Renderer&) = delete;

  void draw(const Camera& camera, int viewportWidth, int viewportHeight);

 private:
  void setupQuad(float aspectRatio);
  void bindSelectedTexture();

  std::shared_ptr<const AppState> state;

  Shader shader;
  Texture texture;
  Texture filteredTexture;
  Texture clusteredTexture;

  Image image;

  unsigned int VAO = 0;
  unsigned int VBO = 0;
  unsigned int EBO = 0;

  BilateralFilterStep bilateralFilter;
  KMeansStep kMeansStep;
};
