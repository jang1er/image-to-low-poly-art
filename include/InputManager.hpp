#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <functional>
#include <unordered_map>
#include <vector>

// Callback signature for key events
using KeyCallback = std::function<void(int key, int action, int mods)>;

class InputManager {
 public:
  static void keyCallback(GLFWwindow* window, int key, int scancode, int action,
                          int mods);

  int subscribe(KeyCallback callback);
  void unsubscribe(int token);

  // Returns true while the key is physically held down.
  bool isKeyHeld(int glfwKey) const;

 private:
  void onKey(int key, int action, int mods);

  std::unordered_map<int, bool> heldKeys;

  int nextToken = 0;
  std::vector<std::pair<int, KeyCallback>> subscribers;
};
