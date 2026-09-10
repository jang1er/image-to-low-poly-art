#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <stdexcept>
#include <string>

struct WindowConfig {
  int width = 800;
  int height = 600;
  std::string title = "Image To Low Poly Art";
};

// RAII wrapper around GLFWwindow. Owns the GLFW lifecycle.
class Window {
 public:
  explicit Window(const WindowConfig& config) {
    if (!glfwInit()) {
      throw std::runtime_error("Failed to initialize GLFW");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    handle = glfwCreateWindow(config.width, config.height, config.title.c_str(),
                              nullptr, nullptr);
    if (!handle) {
      glfwTerminate();
      throw std::runtime_error("Failed to create GLFW window");
    }

    glfwMakeContextCurrent(handle);
  }

  ~Window() {
    if (handle) {
      glfwDestroyWindow(handle);
    }
    glfwTerminate();
  }

  // Non-copyable, moveable
  Window(const Window&) = delete;
  Window& operator=(const Window&) = delete;

  Window(Window&& other) noexcept : handle(other.handle) {
    other.handle = nullptr;
  }
  Window& operator=(Window&& other) noexcept {
    if (this != &other) {
      if (handle) glfwDestroyWindow(handle);
      handle = other.handle;
      other.handle = nullptr;
    }
    return *this;
  }

  GLFWwindow* get() const { return handle; }

  int getWidth() const {
    int w, h;
    glfwGetFramebufferSize(handle, &w, &h);
    return w;
  }

  int getHeight() const {
    int w, h;
    glfwGetFramebufferSize(handle, &w, &h);
    return h;
  }

 private:
  GLFWwindow* handle = nullptr;
};
