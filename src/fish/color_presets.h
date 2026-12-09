#pragma once
#include "config/settings.h"
#include <span>
namespace bettabyte::fish {
struct ColorPreset {
  const char *id;
  const char *name;
  Pattern pattern;
  config::Rgb body, fins, accent;
  float metallic;
};
std::span<const ColorPreset> color_presets();
void apply_color_preset(config::Settings::Fish &settings, std::size_t index);
int selected_color_preset(const config::Settings::Fish &settings);
// Original deterministic spatial pigment fields; no textures or temporal recoloring.
config::Rgb body_color(const config::Settings::Fish &settings, float u, float around);
config::Rgb fin_color(const config::Settings::Fish &settings, float ray, float radius);
} // namespace bettabyte::fish
