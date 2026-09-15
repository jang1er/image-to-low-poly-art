#pragma once

#include <Rendering/Shader.hpp>
#include <Rendering/Texture.hpp>
#include <functional>
#include <memory>

#include "AppState.hpp"
#include "BilateralFilter.hpp"
#include "Camera.hpp"
#include "Contour.hpp"
#include "ImageInput.hpp"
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
  void saveImage(const std::string& path) const;

 private:
  void setupQuad(float aspectRatio);
  void bindSelectedTexture();
  void processPipeline(const Camera& camera, int viewportWidth,
                       int viewportHeight);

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

  ImageInputStep imageInputStep;
  BilateralFilterStep bilateralFilter;
  KMeansStep kMeansStep;
  ContourStep contourStep;
  TriangulationStep triangulationStep;
  TextureConversionStep textureConversionStep;
};
