#pragma once
#include "config/settings.h"
#include "ui/color_picker.h"
#include <array>
namespace bettabyte::ui {
class SettingsPanel {
public:
  void toggle(config::Settings &settings);
  void draw(config::Settings &settings, const std::filesystem::path &save_path);
  bool visible = false;
  bool open_monitors = false;
  [[nodiscard]] bool editing_color() const { return visible && picker_.visible; }
  std::string message;

private:
  config::Settings snapshot_{};
  int tab_ = 0;
  bool editing_path_ = false;
  int active_slider_ = -1;
  int preset_index_ = 0;
  int plant_index_ = 0;
  ColorPicker picker_;
  int color_target_ = 0;
  std::array<char, 512> exchange_path_{};
};
} // namespace bettabyte::ui
