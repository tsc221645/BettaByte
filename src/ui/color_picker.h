#pragma once

#include "config/settings.h"
#include <raylib.h>

namespace bettabyte::ui {
class ColorPicker {
public:
  bool visible = false;
  void open(config::Rgb color, const char *label, Vector2 origin);
  void cancel(config::Rgb &color);
  void draw(config::Rgb &color, float opacity = 0.75F);

private:
  config::Rgb original_{};
  const char *label_ = "Color";
  Vector2 origin_{};
  float hue_ = 0, saturation_ = 0, value_ = 0;
  int drag_ = 0;
  bool opening_ = false;
};
} // namespace bettabyte::ui
