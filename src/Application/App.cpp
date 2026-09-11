#include <glad/gl.h>
#include <spdlog/spdlog.h>

#include <Application/App.hpp>
#include <opencv2/core/base.hpp>

#include "GLFW/glfw3.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

App::App(const WindowConfig& config) : window(config) {
  if (!gladLoadGL(glfwGetProcAddress)) {
    throw std::runtime_error("Failed to initialize GLAD");
  }

  // The window user pointer is the InputManager so that the static GLFW key
  // callback can dispatch into it. App subscribes to InputManager for events
  // that require application-level handling (e.g. escape to quit).
  glfwSetWindowUserPointer(window.get(), &inputManager);
  glfwSetKeyCallback(window.get(), &InputManager::keyCallback);
  glfwSetFramebufferSizeCallback(window.get(), &App::framebufferSizeCallback);

  state = std::make_shared<AppState>();

  camera = std::make_unique<Camera>();
  renderer = std::make_unique<Renderer>(state, [&](int& width, int& height) {
    glfwGetFramebufferSize(window.get(), &width, &height);
  });

  glViewport(0, 0, window.getWidth(), window.getHeight());

  // Subscribe to key events that App itself cares about
  inputManager.subscribe([this](int key, int action, int /*mods*/) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
      glfwSetWindowShouldClose(window.get(), GLFW_TRUE);
    }

    if (key == GLFW_KEY_1 && action == GLFW_PRESS) {
      state->textureStep = TextureStep::Original;
    }

    if (key == GLFW_KEY_2 && action == GLFW_PRESS) {
      state->textureStep = TextureStep::Filtered;
    }

    if (key == GLFW_KEY_3 && action == GLFW_PRESS) {
      state->textureStep = TextureStep::Clustered;
    }

    if (key == GLFW_KEY_4 && action == GLFW_PRESS) {
      state->textureStep = TextureStep::LowPoly;
    }
  });

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

  ImGui_ImplGlfw_InitForOpenGL(window.get(), true);
  ImGui_ImplOpenGL3_Init();

  spdlog::info("App initialized ({}x{})", window.getWidth(),
               window.getHeight());
}

App::~App() {
  // properly cleanup imgui relevant resources
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
}

int App::run() {
  while (!glfwWindowShouldClose(window.get())) {
    glfwPollEvents();

    // ImGui
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    camera->update(inputManager);
    auto start = std::chrono::high_resolution_clock::now();
    renderer->draw(*camera, window.getWidth(), window.getHeight());

    this->appUI.render(*state);

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    spdlog::info("Frame took {:.3f}ms", elapsed.count() * 1000);
    glfwSwapBuffers(window.get());
  }
  return 0;
}

void App::framebufferSizeCallback(GLFWwindow* window, int width, int height) {
  // The user pointer is InputManager, not App — so we just update the viewport
  // directly. If App needs to react to resize events in the future, store App*
  // as a second pointer or route it through InputManager.
  glViewport(0, 0, width, height);
}
