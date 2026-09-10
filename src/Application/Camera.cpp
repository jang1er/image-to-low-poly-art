#include <GLFW/glfw3.h>

#include <Camera.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/glm.hpp>

glm::mat4 Camera::getViewMatrix() const {
  return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
}

void Camera::update(const InputManager& input) {
  const glm::vec3 right = glm::normalize(glm::cross(cameraFront, cameraUp));

  if (input.isKeyHeld(GLFW_KEY_W)) cameraPos += cameraFront * cameraSpeed;
  if (input.isKeyHeld(GLFW_KEY_S)) cameraPos -= cameraFront * cameraSpeed;
  if (input.isKeyHeld(GLFW_KEY_A)) cameraPos -= right * cameraSpeed;
  if (input.isKeyHeld(GLFW_KEY_D)) cameraPos += right * cameraSpeed;

  if (input.isKeyHeld(GLFW_KEY_R)) {
    cameraPos = defaultCameraPos;
    cameraFront = defaultCameraFront;
    cameraUp = defaultCameraUp;
  }
}
