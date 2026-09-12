
#include "AppState.hpp"
#include "Controls/CameraControls.hpp"
#include "Controls/RenderingControls.hpp"
#include "Layout/LayoutContext.hpp"
#include "imgui.h"

namespace UI {

namespace Layout {
using namespace UI;
void renderTopMenuBar(AppState& state, const LayoutContext& layout) {
  constexpr ImGuiWindowFlags flags =
      ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
      ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
      ImGuiWindowFlags_NoSavedSettings |
      ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_MenuBar;

  ImGui::SetNextWindowPos(ImVec2(layout.workPosX, layout.workPosY),
                          ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(layout.menuBarWidth, ImGui::GetFrameHeight()),
                           ImGuiCond_Always);

  if (ImGui::Begin("TopMenuBar", nullptr, flags)) {
    if (ImGui::BeginMenuBar()) {
      if (ImGui::BeginMenu("Camera")) {
        Controls::renderCameraControls(state);
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Render")) {
        Controls::renderRenderingControls(state);
        ImGui::EndMenu();
      }

      ImGui::EndMenuBar();
    }
  }

  ImGui::End();
}

}  // namespace Layout
}  // namespace UI
