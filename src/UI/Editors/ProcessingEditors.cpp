
#include "UI/Editors/ProcessingEditors.hpp"

#include <algorithm>

#include "AppState.hpp"
#include "imgui.h"
#include "misc/cpp/imgui_stdlib.h"

void UI::Editors::renderImageInput(AppState& state) {
  ImGui::Text("Image Path");
  ImGui::InputText("path", &state.imagePath);
}

void UI::Editors::renderImageFiltering(AppState& state) {
  auto& settings = state.bilateralFilterSettings;

  ImGui::InputFloat("Sigma Color", &settings.preFilterSigmaColor);
  ImGui::InputFloat("Sigma Space", &settings.preFilterSigmaDepth);
  int kernelSize = static_cast<int>(settings.preFilterKernelSize);
  ImGui::InputInt("Kernel Size", &kernelSize);
  settings.preFilterKernelSize =
      static_cast<unsigned int>(std::min(0, kernelSize));
}
