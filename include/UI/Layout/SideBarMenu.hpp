#pragma once

#include <functional>

#include "AppState.hpp"
#include "UI/Layout/LayoutContext.hpp"
namespace UI {
namespace Layout {
void renderSideBar(AppState& state, const LayoutContext& layout,
                   const std::function<void(const std::string&)>& saveImage);
}
}  // namespace UI
