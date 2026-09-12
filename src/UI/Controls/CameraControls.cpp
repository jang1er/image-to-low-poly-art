#include <Controls/CameraControls.hpp>

#include "AppState.hpp"
#include "imgui.h"

void UI::Controls::renderCameraControls(AppState& state) {
  if (ImGui::MenuItem("Reset Camera")) {
  }
  if (ImGui::BeginMenu("Camera Type")) {
    // camera settings
    // static
    // moveable
    // orbital moveable
    ImGui::EndMenu();
  }
}
