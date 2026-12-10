#include "rendering/betta.h"
#include "fish/color_presets.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <raylib.h>

namespace bettabyte::rendering {
namespace {
constexpr float pi = 3.14159265F;
using simulation::Vec3;

Color palette(config::Rgb rgb) {
  return {static_cast<unsigned char>(rgb.r), static_cast<unsigned char>(rgb.g),
          static_cast<unsigned char>(rgb.b), 255};
}

Vec3 cross(Vec3 a, Vec3 b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

Color mix(Color a, Color b, float t) {
  t = std::clamp(t, 0.0F, 1.0F);
  auto channel = [t](unsigned char x, unsigned char y) {
    return static_cast<unsigned char>(static_cast<float>(x) * (1 - t) + static_cast<float>(y) * t);
  };
  return {channel(a.r, b.r), channel(a.g, b.g), channel(a.b, b.b), 255};
}

Color shade(Color color, float light) {
  auto channel = [light](unsigned char value) {
    return static_cast<unsigned char>(std::clamp(static_cast<float>(value) * light, 0.0F, 255.0F));
  };
  return {channel(color.r), channel(color.g), channel(color.b), 255};
}

struct Shape {
  const simulation::Fish &fish;
  const config::Settings::Fish &settings;
  fish::Form form;
  Vec3 forward;
  Vec3 side;
  Vec3 up;

  Vector3 point(float x, float y, float z) const {
    z += fish::body_lateral_offset(x, fish.swim_phase, fish.swim_effort, fish.turn_bend,
                                   fish.animation_intensity);
    if (x > 0.45F) {
      y *= form.head;
      z *= form.head;
    }
    const auto p = fish.position + (forward * (x * form.body_length) + up * (y * form.body_height) +
                                    side * (z * form.body_width)) *
                                       fish.size;
    return {p.x, p.y, p.z};
  }
};

void triangle(Vector3 a, Vector3 b, Vector3 c, Color color, float metallic = 0) {
  const Vec3 ab{b.x - a.x, b.y - a.y, b.z - a.z}, ac{c.x - a.x, c.y - a.y, c.z - a.z};
  const auto normal = cross(ab, ac).normalized();
  // Two-sided membrane lighting reveals folds as the fish rotates.
  const float incidence = std::abs(normal.x * 0.28F + normal.y * 0.65F + normal.z * 0.70F);
  auto lit = shade(color, 0.35F + 0.7F * incidence);
  lit = mix(lit, WHITE, std::pow(incidence, 18.0F) * metallic * 0.5F);
  DrawTriangle3D(a, b, c, lit);
  DrawTriangle3D(c, b, a, lit);
}

Color membrane(float ray, float radius, const config::Settings::Fish &settings) {
  const float ribs = 0.5F + 0.5F * std::cos(ray * 2 * pi * 24.0F);
  const auto rgb = fish::fin_color(settings, ray, radius);
  const Color base{static_cast<unsigned char>(rgb.r), static_cast<unsigned char>(rgb.g),
                   static_cast<unsigned char>(rgb.b), 255};
  Color color = shade(base, 0.3F + 0.7F * ribs);
  const float edge = std::clamp((radius - 0.87F) * 7.7F, 0.0F, 1.0F);
  return mix(color, mix(base, WHITE, 0.2F), edge * 0.3F);
}

void tail(const Shape &shape) {
  constexpr int rays = 80, rings = 14;
  auto vertex = [&](int i, int j) {
    const float u = static_cast<float>(i) / rays, r = static_cast<float>(j) / rings;
    const auto p =
        fish::tail_point(shape.form, u, r, shape.fish.animation_time,
                         shape.fish.swim_phase - shape.fish.turn_bend * 0.55F,
                         shape.fish.animation_intensity * (0.25F + 0.75F * shape.fish.swim_effort));
    return shape.point(p.x, p.y, p.z);
  };
  for (int i = 0; i < rays; ++i)
    for (int j = 0; j < rings; ++j) {
      const float u = (static_cast<float>(i) + 0.5F) / rays;
      const float r = (static_cast<float>(j) + 0.5F) / rings;
      const auto color = membrane(u, r, shape.settings);
      triangle(vertex(i, j), vertex(i + 1, j), vertex(i + 1, j + 1), color);
      triangle(vertex(i, j), vertex(i + 1, j + 1), vertex(i, j + 1), color);
    }
}

// Dorsal and anal fins grow along the back/belly, rather than from a single fan root.
void ribbon(const Shape &shape, float sign) {
  constexpr int rays = 56, rings = 12;
  auto vertex = [&](int i, int j) {
    const float u = static_cast<float>(i) / rays, r = static_cast<float>(j) / rings;
    const auto p = fish::ribbon_point(
        shape.form, u, r, sign, shape.fish.animation_time, shape.fish.swim_phase,
        shape.fish.animation_intensity * (0.45F + 0.55F * shape.fish.swim_effort));
    return shape.point(p.x, p.y, p.z);
  };
  for (int i = 0; i < rays; ++i)
    for (int j = 0; j < rings; ++j) {
      const auto color =
          membrane(static_cast<float>(i) / rays, static_cast<float>(j) / rings, shape.settings);
      triangle(vertex(i, j), vertex(i + 1, j), vertex(i + 1, j + 1), color);
      triangle(vertex(i, j), vertex(i + 1, j + 1), vertex(i, j + 1), color);
    }
}

struct Section {
  float x, height, width, center;
};
constexpr std::array<Section, 9> sections{{{-1.02F, 0.065F, 0.045F, 0.0F},
                                           {-0.78F, 0.13F, 0.08F, 0.01F},
                                           {-0.45F, 0.23F, 0.13F, 0.025F},
                                           {-0.05F, 0.31F, 0.18F, 0.035F},
                                           {0.30F, 0.32F, 0.19F, 0.045F},
                                           {0.56F, 0.26F, 0.16F, 0.06F},
                                           {0.76F, 0.18F, 0.12F, 0.08F},
                                           {0.94F, 0.075F, 0.065F, 0.11F},
                                           {0.99F, 0.0F, 0.0F, 0.12F}}};

void body(const Shape &shape) {
  constexpr int slices = 64, segments = 48;
  auto profile = [](float u) {
    const float scaled = u * static_cast<float>(sections.size() - 1);
    const auto index = std::min(static_cast<std::size_t>(scaled), sections.size() - 2);
    const float t = scaled - static_cast<float>(index);
    const auto a = sections[index], b = sections[index + 1];
    return Section{a.x + (b.x - a.x) * t, a.height + (b.height - a.height) * t,
                   a.width + (b.width - a.width) * t, a.center + (b.center - a.center) * t};
  };
  auto vertex = [&](int i, int j) {
    const float u = static_cast<float>(i) / slices;
    const auto section = profile(u);
    const float angle = 2 * pi * static_cast<float>(j) / segments;
    const float relief = shape.settings.color_pattern == fish::Pattern::Dragon ? 0.055F : 0.015F;
    const float bump =
        1.0F + relief * std::cos(static_cast<float>(j) * pi + static_cast<float>(i) * pi);
    return shape.point(section.x, section.center + section.height * std::cos(angle) * bump,
                       section.width * std::sin(angle) * bump);
  };
  for (int i = 0; i < slices; ++i)
    for (int j = 0; j < segments; ++j) {
      const float u = static_cast<float>(i) / slices;
      const float a = 2 * pi * static_cast<float>(j) / segments;
      const float scale =
          0.5F + 0.5F * std::cos(static_cast<float>(i) * 2.4F + static_cast<float>(j % 2) * pi);
      const auto rgb = fish::body_color(shape.settings, u, static_cast<float>(j) / segments);
      const Color base{static_cast<unsigned char>(rgb.r), static_cast<unsigned char>(rgb.g),
                       static_cast<unsigned char>(rgb.b), 255};
      Color color = shade(base, 0.45F + (scale * 0.5F + 0.05F) * shape.settings.pattern);
      color = shade(color, 0.78F + 0.22F * std::sin(a));
      triangle(vertex(i, j), vertex(i + 1, j), vertex(i + 1, j + 1), color,
               shape.settings.metallic);
      triangle(vertex(i, j), vertex(i + 1, j + 1), vertex(i, j + 1), color,
               shape.settings.metallic);
    }
}
} // namespace

void draw_betta(const simulation::Fish &fish, const config::Settings::Fish &settings) {
  const auto forward = fish.forward.normalized();
  auto side = cross(forward, {0, 1, 0}).normalized();
  if (side.length_squared() < 0.01F)
    side = {0, 0, 1};
  const auto upright = cross(side, forward).normalized();
  const float bank = fish.roll + fish.bank * std::min(1.0F, fish.animation_intensity);
  const Shape shape{fish,
                    settings,
                    fish::form(settings.variety),
                    forward,
                    side * std::cos(bank) + upright * std::sin(bank),
                    upright * std::cos(bank) - side * std::sin(bank)};
  tail(shape);
  ribbon(shape, 1);
  ribbon(shape, -1);
  body(shape);
  for (float sign : {-1.0F, 1.0F}) {
    const float eye_size = fish.size * shape.form.head;
    DrawSphereEx(shape.point(0.72F, 0.14F, sign * 0.105F), 0.054F * eye_size, 12, 16,
                 {69, 97, 131, 255});
    DrawSphereEx(shape.point(0.728F, 0.145F, sign * 0.14F), 0.036F * eye_size, 12, 16,
                 {3, 7, 13, 255});
    DrawSphereEx(shape.point(0.735F, 0.16F, sign * 0.162F), 0.009F * eye_size, 6, 8,
                 {189, 222, 241, 255});
    // Gill cover follows the cheek; subtle strokes survive the ASCII conversion.
    for (int j = 0; j < 12; ++j) {
      const float a = -1.1F + static_cast<float>(j) * 0.18F;
      const float b = a + 0.18F;
      DrawLine3D(
          shape.point(0.49F - 0.08F * std::cos(a), 0.04F + 0.22F * std::sin(a), sign * 0.169F),
          shape.point(0.49F - 0.08F * std::cos(b), 0.04F + 0.22F * std::sin(b), sign * 0.169F),
          {20, 31, 58, 255});
    }
    // Small pectorals beat faster than the trailing median fins.
    const auto root = shape.point(0.37F, -0.04F, sign * 0.18F);
    const float ear = settings.elephant_ears ? 2.8F : shape.form.pectoral_size;
    for (int i = 0; i < 16; ++i) {
      const float a = static_cast<float>(i) * pi / 24;
      const float b = static_cast<float>(i + 1) * pi / 24;
      const float flutter =
          (0.045F + 0.035F * (1 - fish.swim_effort)) *
          std::sin(fish.animation_time * (8.0F + 3.0F * fish.swim_effort) + sign * 1.1F) *
          fish.animation_intensity;
      auto edge = [&](float angle) {
        return shape.point(0.37F - std::sin(angle) * 0.30F * ear,
                           -0.04F - std::cos(angle) * 0.27F * ear,
                           sign * (0.18F + std::sin(angle) * 0.18F * ear + flutter));
      };
      triangle(root, edge(a), edge(b),
               shade(palette(ear > 1 ? settings.accent
                                     : fish::fin_color(settings, static_cast<float>(i) / 16, 1)),
                     0.8F));
    }
    triangle(shape.point(0.35F, -0.23F, sign * 0.06F),
             shape.point(0.03F, -0.80F * shape.form.pelvic_length, sign * 0.08F),
             shape.point(0.13F, -0.26F, sign * 0.09F), mix(palette(settings.fins), WHITE, 0.2F));
  }
  DrawLine3D(shape.point(0.955F, 0.10F, -0.04F), shape.point(0.955F, 0.10F, 0.04F),
             {9, 20, 37, 255});
}
} // namespace bettabyte::rendering
