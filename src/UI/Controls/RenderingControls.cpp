
#include "UI/Controls/RenderingControls.hpp"

#include "imgui.h"

void UI::Controls::renderRenderingControls(AppState& state) {
  if (ImGui::BeginMenu("Used Texture")) {
    if (ImGui::MenuItem("Original")) {
      state.textureStep = TextureStep::Original;
    }
    if (ImGui::MenuItem("Bilateral Filter")) {
      state.textureStep = TextureStep::Filtered;
    }
    if (ImGui::MenuItem("KMeans Cluster")) {
      state.textureStep = TextureStep::Clustered;
    }
    if (ImGui::MenuItem("Low Poly")) {
      state.textureStep = TextureStep::LowPoly;
    }
    ImGui::EndMenu();
  }
}
