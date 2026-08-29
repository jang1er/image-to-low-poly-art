#include <Camera.hpp>

#include "GLFW/glfw3.h"
#include "glm/ext/matrix_transform.hpp"

glm::mat4 Camera::getViewMatrix() const {
  return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
}

void Camera::keyCallback(GLFWwindow *window, int key, int scancode, int action,
                         int mods) {
  auto *camera = static_cast<Camera *>(glfwGetWindowUserPointer(window));
  if (camera) {
    camera->processKeyboardInput(key, scancode, action, mods);
  }
}

void Camera::processKeyboardInput(int key, int scancode, int action, int mods) {
  if (action != GLFW_PRESS && action != GLFW_REPEAT) {
    return;
  }

  if (key == GLFW_KEY_W) {
    cameraPos += cameraFront * cameraSpeed;
  }
  if (key == GLFW_KEY_S) {
    cameraPos -= cameraFront * cameraSpeed;
  }
  if (key == GLFW_KEY_A) {
    cameraPos -=
        glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
  }
  if (key == GLFW_KEY_D) {
    cameraPos +=
        glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
  }

  if (key == GLFW_KEY_R) {
    cameraPos = defaultCameraPos;
    cameraFront = defaultCameraFront;
    cameraUp = defaultCameraUp;
  }
}
