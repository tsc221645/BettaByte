#include "ui/color_picker.h"

#include <algorithm>

namespace bettabyte::ui {
namespace {
Color rgb(config::Rgb color) {
  return {static_cast<unsigned char>(color.r), static_cast<unsigned char>(color.g),
          static_cast<unsigned char>(color.b), 255};
}
} // namespace

void ColorPicker::open(config::Rgb color, const char *label, Vector2 origin) {
  original_ = color;
  label_ = label;
  origin_ = origin;
  visible = true;
  drag_ = 0;
  opening_ = true;
  const auto hsv = ColorToHSV(rgb(color));
  hue_ = hsv.x;
  saturation_ = hsv.y;
  value_ = hsv.z;
}

void ColorPicker::cancel(config::Rgb &color) {
  color = original_;
  visible = false;
  drag_ = 0;
}

void ColorPicker::draw(config::Rgb &color, float opacity) {
  if (!visible)
    return;
  const float x =
      std::clamp(origin_.x, 8.0F, std::max(8.0F, static_cast<float>(GetScreenWidth()) - 310));
  const float y =
      std::clamp(origin_.y, 8.0F, std::max(8.0F, static_cast<float>(GetScreenHeight()) - 354));
  const Rectangle bounds{x, y, 302, 346}, square{x + 18, y + 42, 208, 208},
      hue_bar{x + 244, y + 42, 22, 208};
  const Rectangle done{x + 18, y + 302, 120, 28}, cancel_button{x + 154, y + 302, 130, 28};
  const auto mouse = GetMousePosition();
  if (!opening_) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      if (CheckCollisionPointRec(mouse, square))
        drag_ = 1;
      else if (CheckCollisionPointRec(mouse, hue_bar))
        drag_ = 2;
      else if (CheckCollisionPointRec(mouse, done)) {
        visible = false;
        drag_ = 0;
        return;
      } else if (CheckCollisionPointRec(mouse, cancel_button)) {
        cancel(color);
        return;
      } else if (!CheckCollisionPointRec(mouse, bounds)) {
        visible = false;
        drag_ = 0;
        return;
      }
    }
    if (drag_ != 0 && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
      if (drag_ == 1) {
        saturation_ = std::clamp((mouse.x - square.x) / square.width, 0.0F, 1.0F);
        value_ = 1.0F - std::clamp((mouse.y - square.y) / square.height, 0.0F, 1.0F);
      } else
        hue_ = std::clamp((mouse.y - hue_bar.y) / hue_bar.height, 0.0F, 1.0F) * 359.99F;
      // Retain HSV while editing so hue is not lost when choosing gray or black.
      const auto selected = ColorFromHSV(hue_, saturation_, value_);
      color = {selected.r, selected.g, selected.b};
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
      drag_ = 0;
  }
  opening_ = false;
  DrawRectangle(static_cast<int>(x) + 5, static_cast<int>(y) + 5, 302, 346, Fade(BLACK, 0.12F));
  DrawRectangleRec(bounds, Fade({18, 31, 43, 255}, opacity));
  DrawRectangleLinesEx(bounds, 1, {101, 205, 183, 255});
  DrawText(label_, static_cast<int>(x) + 18, static_cast<int>(y) + 14, 18, {184, 239, 224, 255});
  DrawRectangleGradientH(static_cast<int>(square.x), static_cast<int>(square.y), 208, 208, WHITE,
                         ColorFromHSV(hue_, 1, 1));
  DrawRectangleGradientV(static_cast<int>(square.x), static_cast<int>(square.y), 208, 208,
                         {0, 0, 0, 0}, BLACK);
  for (int row = 0; row < 208; ++row) {
    const float hue = static_cast<float>(row) / 207.0F * 359.99F;
    DrawRectangle(static_cast<int>(hue_bar.x), static_cast<int>(hue_bar.y) + row, 22, 1,
                  ColorFromHSV(hue, 1, 1));
  }
  const int marker_x = static_cast<int>(square.x + saturation_ * square.width);
  const int marker_y = static_cast<int>(square.y + (1 - value_) * square.height);
  DrawCircleLines(marker_x, marker_y, 6, BLACK);
  DrawCircleLines(marker_x, marker_y, 5, WHITE);
  const float hue_y = hue_bar.y + hue_ / 359.99F * hue_bar.height;
  DrawRectangleLinesEx({hue_bar.x - 3, hue_y - 3, hue_bar.width + 6, 6}, 1, WHITE);
  DrawRectangle(static_cast<int>(x) + 18, static_cast<int>(y) + 266, 32, 20, rgb(color));
  DrawText(TextFormat("#%02X%02X%02X", color.r, color.g, color.b), static_cast<int>(x) + 60,
           static_cast<int>(y) + 270, 16, WHITE);
  DrawRectangleRec(done, {33, 76, 76, 255});
  DrawText("Listo", static_cast<int>(done.x) + 12, static_cast<int>(done.y) + 7, 14, WHITE);
  DrawRectangleRec(cancel_button, {41, 52, 66, 255});
  DrawText("Cancelar", static_cast<int>(cancel_button.x) + 12,
           static_cast<int>(cancel_button.y) + 7, 14, WHITE);
}
} // namespace bettabyte::ui
