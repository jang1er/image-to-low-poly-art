
#include "UIComponent.hpp"
class AppUI : public UIComponent {
 public:
  AppUI();
  void render(AppState& state) override;
};
