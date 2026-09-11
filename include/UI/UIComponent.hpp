#pragma once

#include <Application/AppState.hpp>

class UIComponent {
 public:
  virtual ~UIComponent() = default;
  virtual void render(AppState& state) = 0;
};
