
#include "UIComponent.hpp"
class AppUI : public UIComponent {
 public:
  AppUI();
  void render(
      AppState& state,
      const std::function<void(const std::string&)>& saveImage) override;
};
