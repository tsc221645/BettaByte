#include "fish/color_presets.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace bettabyte::fish {
namespace {
constexpr std::array<ColorPreset, 17> presets{
    {{"red", "Red", Pattern::Solid, {220, 39, 57}, {220, 39, 57}, {245, 151, 144}, 0.2F},
     {"orange", "Orange", Pattern::Solid, {241, 119, 35}, {241, 119, 35}, {255, 211, 130}, 0.2F},
     {"yellow", "Yellow", Pattern::Solid, {235, 205, 58}, {235, 205, 58}, {255, 243, 168}, 0.2F},
     {"green", "Green", Pattern::Solid, {45, 177, 112}, {45, 177, 112}, {156, 237, 177}, 0.55F},
     {"turquoise",
      "Turquoise",
      Pattern::Solid,
      {38, 189, 191},
      {38, 189, 191},
      {163, 244, 230},
      0.65F},
     {"blue", "Blue", Pattern::Solid, {40, 100, 228}, {40, 100, 228}, {152, 207, 255}, 0.65F},
     {"steel", "Steel", Pattern::Solid, {128, 154, 185}, {128, 154, 185}, {218, 232, 245}, 0.85F},
     {"black", "Black", Pattern::Solid, {25, 28, 37}, {25, 28, 37}, {84, 92, 112}, 0.35F},
     {"white", "White", Pattern::Solid, {239, 231, 217}, {239, 231, 217}, {255, 249, 239}, 0.2F},
     {"bicolor", "Bicolor", Pattern::Bicolor, {57, 126, 222}, {213, 52, 93}, {243, 202, 212}, 0.4F},
     {"butterfly",
      "Butterfly",
      Pattern::Butterfly,
      {51, 118, 225},
      {43, 89, 207},
      {241, 238, 230},
      0.45F},
     {"marble", "Marble", Pattern::Marble, {235, 228, 214}, {225, 76, 94}, {38, 71, 155}, 0.35F},
     {"dalmatian",
      "Dalmatian",
      Pattern::Dalmatian,
      {240, 151, 66},
      {241, 165, 85},
      {122, 44, 48},
      0.2F},
     {"multicolor",
      "Multicolor",
      Pattern::Multicolor,
      {224, 219, 202},
      {208, 59, 93},
      {39, 115, 198},
      0.45F},
     {"orchid", "Orchid", Pattern::Orchid, {18, 21, 31}, {18, 21, 31}, {73, 139, 236}, 0.45F},
     {"dragon", "Dragon Scale", Pattern::Dragon, {216, 225, 226}, {36, 48, 65}, {40, 66, 84}, 1.0F},
     {"pineapple",
      "Pineapple",
      Pattern::Pineapple,
      {236, 205, 74},
      {232, 186, 62},
      {43, 38, 29},
      0.4F}}};
config::Rgb mix(config::Rgb a, config::Rgb b, float t) {
  t = std::clamp(t, 0.0F, 1.0F);
  return {static_cast<int>(
              std::lround(static_cast<float>(a.r) * (1 - t) + static_cast<float>(b.r) * t)),
          static_cast<int>(
              std::lround(static_cast<float>(a.g) * (1 - t) + static_cast<float>(b.g) * t)),
          static_cast<int>(
              std::lround(static_cast<float>(a.b) * (1 - t) + static_cast<float>(b.b) * t))};
}
float field(float x, float y) {
  return std::sin(x * 31 + y * 7) * std::sin(y * 23 - x * 11) + 0.35F * std::sin(x * 49 + y * 39);
}
bool spot(float x, float y) {
  const int ix = static_cast<int>(std::floor(x * 13)), iy = static_cast<int>(std::floor(y * 17));
  const float dx = x * 13 - std::floor(x * 13) - 0.5F, dy = y * 17 - std::floor(y * 17) - 0.5F;
  return ((ix * 17 + iy * 31) % 7 + 7) % 7 < 2 && dx * dx + dy * dy < 0.065F;
}
} // namespace
std::span<const ColorPreset> color_presets() { return presets; }
void apply_color_preset(config::Settings::Fish &s, std::size_t index) {
  if (index >= presets.size())
    return;
  const auto &p = presets[index];
  s.body = p.body;
  s.fins = p.fins;
  s.accent = p.accent;
  s.color_pattern = p.pattern;
  s.metallic = p.metallic;
}
int selected_color_preset(const config::Settings::Fish &s) {
  for (std::size_t i = 0; i < presets.size(); ++i) {
    const auto &p = presets[i];
    if (s.body == p.body && s.fins == p.fins && s.accent == p.accent &&
        s.color_pattern == p.pattern && std::abs(s.metallic - p.metallic) < 0.001F)
      return static_cast<int>(i);
  }
  return -1;
}
config::Rgb body_color(const config::Settings::Fish &s, float u, float around) {
  const auto mode = s.color_pattern;
  auto color = s.body;
  if (mode == Pattern::Marble || mode == Pattern::Multicolor) {
    const float noise = field(u, around);
    color = noise > 0.25F ? s.accent : (noise < -0.25F ? s.fins : s.body);
  }
  // Staggered diamond boundaries approximate outlined scales in the references.
  const float x = u * 28, y = around * 24;
  const float row = std::floor(y);
  const float dx = std::abs((x + 0.5F * std::fmod(row, 2.0F)) -
                            std::floor(x + 0.5F * std::fmod(row, 2.0F)) - 0.5F);
  const float dy = std::abs(y - row - 0.5F);
  if (mode == Pattern::Pineapple || mode == Pattern::Dragon || s.variety == Variety::Alien) {
    if (dx + dy > 0.67F)
      color = mode == Pattern::Dragon
                  ? s.fins
                  : (mode == Pattern::Pineapple ? s.accent : config::Rgb{13, 24, 30});
  }
  return color;
}
config::Rgb fin_color(const config::Settings::Fish &s, float ray, float radius) {
  auto color = s.fins;
  switch (s.color_pattern) {
  case Pattern::Butterfly:
    if (radius > 0.73F)
      color = s.accent;
    break;
  case Pattern::Marble:
  case Pattern::Multicolor: {
    const float noise = field(ray, radius);
    color = noise > 0.25F ? s.accent : (noise < -0.25F ? s.body : s.fins);
  } break;
  case Pattern::Dalmatian:
    if (spot(ray, radius))
      color = s.accent;
    break;
  case Pattern::Orchid:
    color = std::cos(ray * 48 * 3.14159265F) > 0.1F ? s.fins : s.accent;
    break;
  case Pattern::Pineapple:
    if (radius > 0.95F)
      color = s.accent;
    break;
  default:
    break;
  }
  if (s.variety == Variety::Alien && std::cos(ray * 32 * 3.14159265F + radius * 7) > 0.15F)
    color = mix(color, {8, 20, 28}, 0.85F);
  return color;
}
} // namespace bettabyte::fish
