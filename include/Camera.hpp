#include "GLFW/glfw3.h"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"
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

  glm::mat4 getViewMatrix() const;
  static void keyCallback(GLFWwindow *window, int key, int scancode, int action,
                          int mods);
  void processKeyboardInput(int key, int scancode, int action, int mods);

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
