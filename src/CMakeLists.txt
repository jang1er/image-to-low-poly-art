add_executable(myProject
  main.cpp
  App.cpp
  InputManager.cpp
  Renderer.cpp
  Shader.cpp
  Image/stb_image_impl.cpp
  Image/Image.cpp
  Texture.cpp
  Camera.cpp
)

target_include_directories(
myProject PRIVATE
  ${PROJECT_SOURCE_DIR}/include
  ${PROJECT_SOURCE_DIR}/include/Image
)

target_link_libraries(myProject PRIVATE
  delaunator
  spdlog::spdlog
  imgui
  stb_image
  ${OpenCV_LIBS}
  OpenGL::GL
  glm::glm
  glfw
  glad
)

target_compile_features(myProject PRIVATE cxx_std_20)
