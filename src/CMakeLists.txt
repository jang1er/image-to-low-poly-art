add_executable(myProject
  main.cpp
  App.cpp
  InputManager.cpp
  Renderer.cpp
  Shader.cpp
  Image/Image.cpp
  Texture.cpp
  Camera.cpp
  ProcessingSteps/BilateralFilter.cpp
  ProcessingSteps/KMeans.cpp
  ProcessingSteps/Contour.cpp
  ProcessingSteps/Triangulation.cpp
  ProcessingSteps/TextureConversion.cpp
)

target_include_directories(
myProject PRIVATE
  ${PROJECT_SOURCE_DIR}/include
  ${PROJECT_SOURCE_DIR}/include/Image
  ${PROJECT_SOURCE_DIR}/include/ProcessingSteps
  ${PROJECT_SOURCE_DIR}/include/Utils
)

target_link_libraries(myProject PRIVATE
  delaunator
  spdlog::spdlog
  imgui
  ${OpenCV_LIBS}
  OpenGL::GL
  glm::glm
  glfw
  glad
)

target_compile_features(myProject PRIVATE cxx_std_20)
