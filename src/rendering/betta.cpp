#include "rendering/betta.h"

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
  Vec3 forward;
  Vec3 side;
  Vec3 up;

  Vector3 point(float x, float y, float z) const {
    const float flex = std::max(0.0F, 0.4F - x);
    const float strength = 0.014F + fish.velocity.length() * 0.085F;
    z += std::sin(fish.swim_phase + x * 3.0F) * flex * flex * strength * fish.animation_intensity;
    const auto p = fish.position + (forward * x + up * y + side * z) * fish.size;
    return {p.x, p.y, p.z};
  }
};

void triangle(Vector3 a, Vector3 b, Vector3 c, Color color) {
  const Vec3 ab{b.x - a.x, b.y - a.y, b.z - a.z}, ac{c.x - a.x, c.y - a.y, c.z - a.z};
  const auto normal = cross(ab, ac).normalized();
  // Two-sided membrane lighting reveals folds as the fish rotates.
  const float incidence = std::abs(normal.x * 0.28F + normal.y * 0.65F + normal.z * 0.70F);
  const auto lit = shade(color, 0.35F + 0.7F * incidence);
  DrawTriangle3D(a, b, c, lit);
  DrawTriangle3D(c, b, a, lit);
}

Color membrane(float ray, float radius, const config::Settings::Fish &settings) {
  const float ribs = 0.5F + 0.5F * std::cos(ray * 2 * pi * 24.0F);
  const auto rgb = settings.fins;
  const Color base{static_cast<unsigned char>(rgb.r), static_cast<unsigned char>(rgb.g),
                   static_cast<unsigned char>(rgb.b), 255};
  Color color = shade(base, 0.3F + 0.7F * ribs);
  const float marbling = 0.5F + 0.5F * std::sin(ray * 31.0F + radius * 9.0F);
  color = mix(color, mix(base, {230, 185, 230, 255}, 0.4F),
              marbling * radius * 0.48F * settings.pattern);
  const float edge = std::clamp((radius - 0.87F) * 7.7F, 0.0F, 1.0F);
  return mix(color, mix(base, WHITE, 0.4F), edge * 0.65F);
}

void tail(const Shape &shape) {
  constexpr int rays = 80, rings = 14;
  auto vertex = [&](int i, int j) {
    const float u = static_cast<float>(i) / rays, r = static_cast<float>(j) / rings;
    const float a = pi * (0.49F + 1.02F * u);
    const float time = shape.fish.animation_time;
    const float pleat = std::sin(u * 48 * pi + r * 3.0F - time * 1.5F);
    const float scallop = 1.0F + 0.025F * std::cos(u * 48 * pi);
    const float sweep = std::sin(shape.fish.swim_phase - 0.9F) * 0.10F;
    return shape.point(-0.94F + std::cos(a) * 1.35F * r * scallop,
                       std::sin(a) * 1.12F * r * scallop,
                       (pleat * 0.065F * r * r + sweep * r) * shape.fish.animation_intensity);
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
    const float attachment = 0.32F - 1.25F * u;
    const float height = (sign > 0 ? 0.52F : 0.71F) * std::pow(std::sin(pi * u), 0.55F);
    const float trailing = -0.42F * r * u;
    const float fold = std::sin(u * 38 * pi + r * 4.0F - shape.fish.animation_time * 1.6F);
    const float wave = std::sin(shape.fish.swim_phase + u * 2.0F + sign) * 0.055F;
    return shape.point(attachment + trailing, sign * (0.24F * (1 - u) + 0.11F + height * r),
                       (fold * 0.05F + wave) * r * r * shape.fish.animation_intensity);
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
    const float bump =
        1.0F + 0.015F * std::cos(static_cast<float>(j) * pi + static_cast<float>(i) * pi);
    return shape.point(section.x, section.center + section.height * std::cos(angle) * bump,
                       section.width * std::sin(angle) * bump);
  };
  for (int i = 0; i < slices; ++i)
    for (int j = 0; j < segments; ++j) {
      const float u = static_cast<float>(i) / slices;
      const float a = 2 * pi * static_cast<float>(j) / segments;
      const float scale =
          0.5F + 0.5F * std::cos(static_cast<float>(i) * 2.4F + static_cast<float>(j % 2) * pi);
      const auto rgb = shape.settings.body;
      const Color base{static_cast<unsigned char>(rgb.r), static_cast<unsigned char>(rgb.g),
                       static_cast<unsigned char>(rgb.b), 255};
      Color color = shade(base, 0.45F + (scale * 0.5F + 0.05F) * shape.settings.pattern);
      color = mix(color, {43, 38, 66, 255}, std::clamp((u - 0.67F) * 2.0F, 0.0F, 0.6F));
      color = shade(color, 0.78F + 0.22F * std::sin(a));
      triangle(vertex(i, j), vertex(i + 1, j), vertex(i + 1, j + 1), color);
      triangle(vertex(i, j), vertex(i + 1, j + 1), vertex(i, j + 1), color);
    }
}
} // namespace

void draw_betta(const simulation::Fish &fish, const config::Settings::Fish &settings) {
  const auto forward = fish.forward.normalized();
  auto side = cross(forward, {0, 1, 0}).normalized();
  if (side.length_squared() < 0.01F)
    side = {0, 0, 1};
  const Shape shape{fish, settings, forward, side, cross(side, forward).normalized()};
  tail(shape);
  ribbon(shape, 1);
  ribbon(shape, -1);
  body(shape);
  for (float sign : {-1.0F, 1.0F}) {
    DrawSphereEx(shape.point(0.72F, 0.14F, sign * 0.105F), 0.054F, 12, 16, {69, 97, 131, 255});
    DrawSphereEx(shape.point(0.728F, 0.145F, sign * 0.14F), 0.036F, 12, 16, {3, 7, 13, 255});
    DrawSphereEx(shape.point(0.735F, 0.16F, sign * 0.162F), 0.009F, 6, 8, {189, 222, 241, 255});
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
    for (int i = 0; i < 16; ++i) {
      const float a = static_cast<float>(i) * pi / 24;
      const float b = static_cast<float>(i + 1) * pi / 24;
      const float flutter =
          0.07F * std::sin(fish.animation_time * 10.0F + sign) * fish.animation_intensity;
      auto edge = [&](float angle) {
        return shape.point(0.37F - std::sin(angle) * 0.30F, -0.04F - std::cos(angle) * 0.27F,
                           sign * (0.24F + std::sin(angle) * 0.18F + flutter));
      };
      triangle(root, edge(a), edge(b), shade(palette(settings.fins), 0.8F));
    }
    triangle(shape.point(0.35F, -0.23F, sign * 0.06F), shape.point(0.03F, -0.80F, sign * 0.08F),
             shape.point(0.13F, -0.26F, sign * 0.09F), mix(palette(settings.fins), WHITE, 0.2F));
  }
  DrawLine3D(shape.point(0.955F, 0.10F, -0.04F), shape.point(0.955F, 0.10F, 0.04F),
             {9, 20, 37, 255});
}
} // namespace bettabyte::rendering
