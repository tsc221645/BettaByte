#include "fish/variety.h"
#include <algorithm>
#include <cmath>

namespace bettabyte::fish {
namespace {
constexpr float pi = 3.14159265F;
}
std::optional<Variety> parse_variety(std::string_view value) {
  for (std::size_t i = 0; i < variety_ids.size(); ++i)
    if (variety_ids[i] == value)
      return static_cast<Variety>(i);
  return {};
}
std::optional<Pattern> parse_pattern(std::string_view value) {
  for (std::size_t i = 0; i < pattern_ids.size(); ++i)
    if (pattern_ids[i] == value)
      return static_cast<Pattern>(i);
  return {};
}
std::string_view id(Variety value) {
  const auto index = static_cast<std::size_t>(value);
  return variety_ids[index < variety_ids.size() ? index : 0];
}
std::string_view id(Pattern value) {
  const auto index = static_cast<std::size_t>(value);
  return pattern_ids[index < pattern_ids.size() ? index : 1];
}
Form form(Variety variety) {
  Form f;
  switch (variety) {
  case Variety::Crowntail:
    f.crown = true;
    f.tail_height = 1.05F;
    f.dorsal_height = 0.65F;
    f.anal_height = 0.85F;
    break;
  case Variety::Plakat:
  case Variety::GiantPlakat:
    f.short_fin = true;
    f.tail_length = 0.65F;
    f.tail_height = 0.55F;
    f.tail_sweep = 0.82F;
    f.dorsal_height = 0.25F;
    f.anal_height = 0.32F;
    f.trailing = 0.15F;
    f.pelvic_length = 1.18F;
    f.flexibility = 0.35F;
    if (variety == Variety::GiantPlakat) {
      f.body_length = 1.16F;
      f.body_height = 1.3F;
      f.body_width = 1.35F;
    }
    break;
  case Variety::Doubletail:
    f.double_tail = true;
    f.body_length = 0.88F;
    f.body_height = 1.18F;
    f.body_width = 1.15F;
    f.dorsal_height = 0.73F;
    f.anal_height = 0.73F;
    f.tail_height = 1.2F;
    break;
  case Variety::Veiltail:
    f.veil = true;
    f.tail_length = 1.62F;
    f.tail_height = 0.7F;
    f.tail_sweep = 0.65F;
    f.dorsal_height = 0.34F;
    f.anal_height = 0.63F;
    f.trailing = 0.7F;
    f.pelvic_length = 1.25F;
    break;
  case Variety::ElephantEar:
    f.pectoral_size = 2.8F;
    break;
  case Variety::Alien:
    f.alien = true;
    f.short_fin = true;
    f.body_length = 1.1F;
    f.body_height = 0.8F;
    f.body_width = 0.8F;
    f.head = 0.82F;
    f.tail_length = 0.75F;
    f.tail_height = 0.6F;
    f.tail_sweep = 0.82F;
    f.dorsal_height = 0.33F;
    f.anal_height = 0.38F;
    f.trailing = 0.22F;
    f.flexibility = 0.4F;
    break;
  default:
    break;
  }
  return f;
}

float body_lateral_offset(float x, float phase, float effort, float turn, float intensity) {
  const float flex = std::clamp((0.55F - x) / 1.6F, 0.0F, 1.0F);
  const float strength = 0.015F + effort * 0.13F + std::abs(turn) * 0.14F;
  return (std::sin(phase + x * 2.5F) * strength - turn * 0.24F) * flex * flex * intensity;
}

simulation::Vec3 tail_point(const Form &f, float u, float r, float time, float phase,
                            float intensity) {
  const float angle = pi * (1.0F + f.tail_sweep * (u - 0.5F)) + (f.veil ? 0.22F : 0.0F);
  float edge = 1 + 0.025F * std::cos(u * 48 * pi);
  if (f.crown)
    edge = 0.62F + 0.38F * std::pow(0.5F + 0.5F * std::cos(u * 40 * pi), 6.0F);
  if (f.double_tail)
    edge *= 0.08F + 0.92F * std::pow(std::abs(2 * u - 1), 0.28F);
  if (f.veil)
    edge *= 0.65F + 0.35F * std::sin(pi * u);
  const float pleat = std::sin(u * 48 * pi + r * 3 - time * 1.5F);
  const float sweep = std::sin(phase - 0.9F - r * 1.4F) * (0.035F + 0.10F * r);
  return {-0.94F + std::cos(angle) * f.tail_length * r * edge,
          std::sin(angle) * f.tail_height * r * edge - (f.veil ? 0.38F * r * r : 0),
          (pleat * 0.065F * r * r + sweep * r) * intensity * f.flexibility};
}

simulation::Vec3 ribbon_point(const Form &f, float u, float r, float sign, float time, float phase,
                              float intensity) {
  const float attachment = 0.32F - 1.25F * u;
  float curve = std::pow(std::max(0.0F, std::sin(pi * u)), 0.55F);
  if (f.double_tail)
    curve = std::pow(std::max(0.0F, std::sin(pi * u)), 0.22F);
  if (f.veil)
    curve *= 0.4F + 0.9F * u;
  if (f.crown)
    curve *= 0.62F + 0.38F * std::pow(0.5F + 0.5F * std::cos(u * 28 * pi), 6.0F);
  float height = (sign > 0 ? f.dorsal_height : f.anal_height) * curve;
  if (sign < 0 && f.short_fin)
    height += 0.13F * u * u;
  const float fold = std::sin(u * 38 * pi + r * 4 - time * 1.6F);
  const float wave = std::sin(phase + u * 2 - r * 1.2F + sign) * 0.075F;
  return {attachment - f.trailing * r * u, sign * (0.24F * (1 - u) + 0.11F + height * r),
          (fold * 0.05F + wave) * r * r * intensity * f.flexibility};
}

simulation::Vec3 envelope(Variety variety, bool ears) {
  const auto f = form(variety);
  const float length = (1.02F + f.tail_length) * f.body_length;
  const float sine = std::sin(maximum_swim_pitch), cosine = std::cos(maximum_swim_pitch);
  auto projected = [&](float x, float y) {
    if (std::atan2(x, y) <= maximum_swim_pitch)
      return std::hypot(x, y);
    return std::max(y, x * sine + y * cosine);
  };
  const float tail_x = f.tail_length * f.body_length, tail_y = f.tail_height * f.body_height;
  const float tail = 0.94F * f.body_length * sine + std::hypot(tail_x * sine, tail_y * cosine) +
                     (f.veil ? 0.38F * f.body_height : 0);
  const float ribbons =
      projected((0.93F + f.trailing) * f.body_length,
                (0.35F + std::max(f.dorsal_height, f.anal_height) + (f.short_fin ? 0.13F : 0)) *
                    f.body_height);
  const float ear = ears ? 2.8F : f.pectoral_size;
  const float pectorals = projected(std::max(0.37F, std::abs(0.37F - 0.3F * ear)) * f.body_length,
                                    (0.04F + 0.27F * ear) * f.body_height);
  const float height =
      std::max({tail, ribbons, pectorals, projected(1.02F * f.body_length, 0.4F * f.body_height),
                projected(0.35F * f.body_length, 0.8F * f.pelvic_length * f.body_height)}) +
      0.12F;
  return {length + 0.25F, height, (ears ? 2.8F : f.pectoral_size) * 0.5F * f.body_width + 0.95F};
}
} // namespace bettabyte::fish
