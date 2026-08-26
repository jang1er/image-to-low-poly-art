add_executable(myProject
  main.cpp
  Renderer.cpp
  Shader.cpp
  Image/stb_image_impl.cpp
)

target_include_directories(
myProject PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include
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
