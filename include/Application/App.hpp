#pragma once

#include <UI/AppUI.hpp>
#include <memory>

#include "AppState.hpp"
#include "Camera.hpp"
#include "InputManager.hpp"
#include "Renderer.hpp"
#include "Utils/Application.hpp"
#include "Window.hpp"

class App {
 public:
  explicit App(const WindowConfig& config = {},
               const Applicattion::CommandlineArgs& args = {});
  ~App();

  // Enters the render loop. Returns the exit code for main().
  int run();

 private:
  void init();
  void onFramebufferResize(int width, int height);

  // GLFW callbacks dispatch to the App instance via the window user pointer.
  // InputManager is the user pointer, so App subscribes via it instead.
  static void framebufferSizeCallback(GLFWwindow* window, int width,
                                      int height);

  Window window;
  InputManager inputManager;
  AppUI appUI;
  std::shared_ptr<AppState> state;

  // Constructed after OpenGL context is ready
  std::unique_ptr<Camera> camera;
  std::unique_ptr<Renderer> renderer;
};
