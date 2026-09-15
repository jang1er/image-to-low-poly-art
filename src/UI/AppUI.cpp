#include <UI/AppUI.hpp>
#include <algorithm>

#include "Layout/SideBarMenu.hpp"
#include "UI/Layout/TopMenuBar.hpp"
#include "imgui.h"

AppUI::AppUI() = default;

void AppUI::render(AppState& state,
                   const std::function<void(const std::string&)>& saveImage) {
  const ImGuiViewport* viewport = ImGui::GetMainViewport();
  const LayoutState& layout = state.layoutState;
  const float sidebarWidth =
      std::clamp(viewport->WorkSize.x * layout.sidebarWidth,
                 viewport->WorkSize.x * layout.minSidebarWidth,
                 viewport->WorkSize.x * layout.maxSidebarWidth);

  const UI::Layout::LayoutContext layoutContext{
      .workPosX = viewport->WorkPos.x,
      .workPosY = viewport->WorkPos.y,
      .workWidth = viewport->WorkSize.x,
      .workHeight = viewport->WorkSize.y,
      .sidebarWidth = sidebarWidth,
      .menuBarWidth = std::max(0.0f, viewport->WorkSize.x - sidebarWidth)};

  UI::Layout::renderTopMenuBar(state, layoutContext);
  UI::Layout::renderSideBar(state, layoutContext, saveImage);
}
