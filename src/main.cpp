#include "Image/Image.hpp"
#include "Texture.hpp"
#define GLFW_INCLUDE_NONE  // stupid hack to stop clang from complaining
#include <GLFW/glfw3.h>
#include <glad/gl.h>

#include <Shader.hpp>
#include <glm/glm.hpp>
#include <iostream>

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);
}

int main() {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window =
      glfwCreateWindow(800, 600, "Image To Low Poly Art", NULL, NULL);
  if (window == NULL) {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);

  if (!gladLoadGL(glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }

  glViewport(0, 0, 800, 600);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  // load image
  Image image("assets/images/bear_cub_cropped.jpg");
  Texture texture(image);
  std::cout << "Image loaded: " << image.getWidth() << "x" << image.getHeight()
            << " with " << image.getChannels() << " channels" << std::endl;

  // scale square to image aspect ratio
  float aspectRatio = static_cast<float>(image.getWidth()) /
                      static_cast<float>(image.getHeight());
  std::cout << "Aspect ratio: " << aspectRatio << std::endl;
  const float halfHeight = 0.5f;
  const float halfWidth = halfHeight * aspectRatio;

  float vertices[] = {
      halfWidth,  halfHeight,  0.0f, 1.0f, 1.0f,  // 0: top right
      halfWidth,  -halfHeight, 0.0f, 1.0f, 0.0f,  // 1: bottom right
      -halfWidth, -halfHeight, 0.0f, 0.0f, 0.0f,  // 2: bottom left
      -halfWidth, halfHeight,  0.0f, 0.0f, 1.0f   // 3: top left
  };

  unsigned int indices[] = {
      0, 1, 3,  // first triangle: top right, bottom right, top left
      1, 2, 3   // second triangle: bottom right, bottom left, top left
  };

  unsigned int VAO;
  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);

  unsigned int VBO;
  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  unsigned int EBO;
  glGenBuffers(1, &EBO);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  Shader shader("assets/shaders/basic.vert", "assets/shaders/basic.frag");

  while (!glfwWindowShouldClose(window)) {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    shader.use();
    texture.bind();
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();
  return 0;
}
