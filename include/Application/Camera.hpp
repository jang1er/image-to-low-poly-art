#pragma once

#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float3.hpp>

#include "InputManager.hpp"

class Camera {
 public:
  Camera() = default;
  Camera(glm::vec3 position, glm::vec3 front, glm::vec3 up)
      : cameraPos(position),
        cameraFront(front),
        cameraUp(up),
        defaultCameraPos(position),
        defaultCameraFront(front),
        defaultCameraUp(up) {}

  // Called once per frame. Reads held-key state so movement is smooth
  // regardless of GLFW_REPEAT firing rate.
  void update(const InputManager& input);

  void resetCamera();

  glm::mat4 getViewMatrix() const;

  void setCameraSpeed(float speed) { cameraSpeed = speed; }
  float getCameraSpeed() const { return cameraSpeed; }

 private:
  glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
  glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
  glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

  glm::vec3 defaultCameraPos = cameraPos;
  glm::vec3 defaultCameraFront = cameraFront;
  glm::vec3 defaultCameraUp = cameraUp;

  float cameraSpeed = 0.05f;
};
