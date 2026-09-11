#include <UI/AppUI.hpp>

#include "imgui.h"

AppUI::AppUI() = default;

void AppUI::render(AppState& state) {
  ImGui::ShowDemoWindow();
  ImGui::Text("%s", state.imagePath.c_str());
}
