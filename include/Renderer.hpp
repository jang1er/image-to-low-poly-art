#pragma once

#include <AppState.hpp>
#include <Camera.hpp>
#include <Shader.hpp>
#include <Texture.hpp>
#include <functional>
#include <memory>

#include "BilateralFilter.hpp"
#include "Contour.hpp"
#include "KMeans.hpp"
#include "TextureConversion.hpp"
#include "Triangulation.hpp"

class Renderer {
 public:
  explicit Renderer(std::shared_ptr<const AppState> state,
                    std::function<void(int&, int&)> windowSizeCallback);
  ~Renderer();

  Renderer(const Renderer&) = delete;
  Renderer& operator=(const Renderer&) = delete;

  void draw(const Camera& camera, int viewportWidth, int viewportHeight);

 private:
  void setupQuad(float aspectRatio);
  void bindSelectedTexture();

  std::shared_ptr<const AppState> state;
  std::function<void(int&, int&)> windowSizeCallback;

  Shader shader;
  Texture texture;
  Texture filteredTexture;
  Texture clusteredTexture;
  Texture lowpolyTexture;

  Image image;

  unsigned int VAO = 0;
  unsigned int VBO = 0;
  unsigned int EBO = 0;

  BilateralFilterStep bilateralFilter;
  KMeansStep kMeansStep;
  ContourStep contourStep;
  TriangulationStep triangulationStep;
  TextureConversionStep textureConversionStep;
};
