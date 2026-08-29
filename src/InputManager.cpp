#include <InputManager.hpp>

void InputManager::keyCallback(GLFWwindow* window, int key, int /*scancode*/,
                               int action, int mods) {
  auto* input = static_cast<InputManager*>(glfwGetWindowUserPointer(window));
  if (input) {
    input->onKey(key, action, mods);
  }
}

void InputManager::onKey(int key, int action, int mods) {
  if (action == GLFW_PRESS) {
    heldKeys[key] = true;
  } else if (action == GLFW_RELEASE) {
    heldKeys[key] = false;
  }

  for (auto& [token, cb] : subscribers) {
    cb(key, action, mods);
  }
}

int InputManager::subscribe(KeyCallback callback) {
  int token = nextToken++;
  subscribers.emplace_back(token, std::move(callback));
  return token;
}

void InputManager::unsubscribe(int token) {
  std::erase_if(subscribers,
                [token](const auto& pair) { return pair.first == token; });
}

bool InputManager::isKeyHeld(int glfwKey) const {
  auto it = heldKeys.find(glfwKey);
  return it != heldKeys.end() && it->second;
}
