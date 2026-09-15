#pragma once

#include <Application/AppState.hpp>
#include <functional>

class UIComponent {
 public:
  virtual ~UIComponent() = default;
  virtual void render(
      AppState& state,
      const std::function<void(const std::string&)>& saveImage) = 0;
};
