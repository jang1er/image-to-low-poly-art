#include <UI/Layout/SideBarMenu.hpp>

#include "AppState.hpp"
#include "UI/Editors/ProcessingEditors.hpp"
#include "imgui.h"

void UI::Layout::renderSideBar(AppState& state, const LayoutContext& layout) {
  ImGui::SetNextWindowPos(
      ImVec2(layout.workPosX + layout.workWidth - layout.sidebarWidth,
             layout.workPosY),
      ImGuiCond_Always);

  ImGui::SetNextWindowSize(ImVec2(layout.sidebarWidth, layout.workHeight),
                           ImGuiCond_Always);

  constexpr ImGuiWindowFlags flags =
      ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
      ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings |
      ImGuiWindowFlags_NoTitleBar;

  if (ImGui::Begin("Controls", nullptr, flags)) {
    if (ImGui::CollapsingHeader("Image Input")) {
      UI::Editors::renderImageInput(state);
    }

    if (ImGui::CollapsingHeader("Image Filtering")) {
      UI::Editors::renderImageFiltering(state);
    }
    if (ImGui::CollapsingHeader("KMeans Clustering")) {
    }
    if (ImGui::CollapsingHeader("Contour Extraction")) {
    }
    if (ImGui::CollapsingHeader("Triangulation")) {
    }
    if (ImGui::CollapsingHeader("Texture Rendering")) {
    }
  }

  ImGui::End();
}
