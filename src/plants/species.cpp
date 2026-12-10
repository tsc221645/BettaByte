#include "plants/species.h"
#include <algorithm>
#include <cmath>

namespace bettabyte::plants {
namespace {
using simulation::Vec3;
constexpr float pi = 3.14159265F;
void stem(std::vector<Triangle> &out, Vec3 a, Vec3 b, float width = 0.018F) {
  for (Vec3 side : {Vec3{width, 0, 0}, Vec3{0, 0, width}}) {
    out.push_back({a - side, a + side, b + side, 0.7F});
    out.push_back({a - side, b + side, b - side, 0.7F});
  }
}
void leaf(std::vector<Triangle> &out, Vec3 base, Vec3 tip, float width, float ripple, float phase,
          int segments = 12) {
  const Vec3 delta = tip - base;
  // A folded, two-sided lance with a raised central vein.
  auto point = [&](int row, int side) {
    const float t = static_cast<float>(row) / static_cast<float>(segments);
    const float profile = std::pow(std::max(0.0F, std::sin(pi * t)), 0.7F);
    const float edge = width * profile * (1 + ripple * std::sin(t * 32 + phase));
    const float s = static_cast<float>(side);
    return base + delta * t +
           Vec3{s * edge, 0.10F * std::sin(pi * t),
                (1 - std::abs(s)) * width * 0.28F * profile + 0.07F * std::sin(t * pi + phase) * t};
  };
  for (int row = 0; row < segments; ++row)
    for (int side : {-1, 0}) {
      const float light =
          (side == 0 ? 0.95F : 0.65F) + 0.12F * std::sin(static_cast<float>(row) * 2 + phase);
      out.push_back({point(row, side), point(row + 1, side), point(row + 1, side + 1), light});
      out.push_back({point(row, side), point(row + 1, side + 1), point(row, side + 1), light});
    }
}
std::vector<Triangle> build(Species species) {
  std::vector<Triangle> out;
  if (species == Species::Marimo) {
    auto point = [](int row, int col) {
      const float theta = pi * static_cast<float>(row) / 18;
      const float phi = 2 * pi * static_cast<float>(col) / 32;
      const float radius = 0.46F * (1 + 0.035F * std::sin(phi * 13 + theta * 17));
      return Vec3{radius * std::sin(theta) * std::cos(phi), 0.46F + radius * std::cos(theta),
                  radius * std::sin(theta) * std::sin(phi)};
    };
    for (int r = 0; r < 18; ++r)
      for (int c = 0; c < 32; ++c) {
        const float light = 0.45F + 0.4F * static_cast<float>(18 - r) / 18 +
                            0.15F * std::sin(static_cast<float>(r * 7 + c * 13));
        out.push_back({point(r, c), point(r + 1, c), point(r + 1, c + 1), light});
        out.push_back({point(r, c), point(r + 1, c + 1), point(r, c + 1), light});
      }
    return out;
  }
  if (species == Species::WaterSprite) {
    for (int branch = 0; branch < 4; ++branch) {
      const float n = static_cast<float>(branch) - 2;
      const Vec3 tip{n * 0.27F, 1.55F + 0.20F * std::cos(n), n * 0.09F};
      stem(out, {}, tip);
      for (int j = 1; j < 7; ++j)
        for (float sign : {-1.0F, 1.0F}) {
          const float t = static_cast<float>(j) / 9;
          const auto root = tip * t;
          const auto end = root + Vec3{sign * (0.32F - 0.16F * t), 0.20F, 0.05F};
          stem(out, root, end, 0.009F);
          for (int k = 1; k <= 3; ++k) {
            const float u = static_cast<float>(k) / 4;
            const auto start = root + (end - root) * u;
            for (float s : {-1.0F, 1.0F})
              leaf(out, start, start + Vec3{sign * 0.09F, s * 0.08F, 0.02F}, 0.022F, 0, 0, 3);
          }
        }
    }
    return out;
  }
  if (species == Species::Anubias) {
    stem(out, {-0.55F, 0.05F, 0}, {0.55F, 0.05F, 0}, 0.035F);
    for (int i = 0; i < 7; ++i) {
      const float n = static_cast<float>(i), x = (n - 3) * 0.16F;
      const Vec3 base{x, 0.05F, 0},
          petiole{x + 0.13F * std::sin(n * 2), 0.35F + 0.12F * std::cos(n), 0.14F * std::sin(n)};
      stem(out, base, petiole);
      leaf(out, petiole, petiole + Vec3{0.25F * std::cos(n), 0.37F, 0.12F * std::sin(n)}, 0.22F,
           0.03F, n);
      stem(out, base, base + Vec3{0.07F, -0.08F, 0.08F}, 0.009F);
    }
    return out;
  }
  const int count = species == Species::Vallisneria ? 13 : 9;
  for (int i = 0; i < count; ++i) {
    const float n = static_cast<float>(i), angle = n * 2.399963F;
    const float height = (species == Species::Vallisneria ? 2.5F
                          : species == Species::Sword     ? 1.9F
                                                          : 1.6F) *
                         (0.65F + 0.35F * std::sin(n * 1.9F) * std::sin(n * 1.9F));
    const Vec3 base{0.13F * std::cos(angle), 0.02F, 0.13F * std::sin(angle)};
    const Vec3 tip{0.65F * std::cos(angle), height, 0.30F * std::sin(angle)};
    float width = 0.13F, ripple = 0.08F;
    if (species == Species::Cryptocoryne) {
      width = 0.19F;
      ripple = 0.24F;
    }
    if (species == Species::Sword)
      width = 0.23F;
    if (species == Species::Vallisneria) {
      width = 0.055F;
      ripple = 0.025F;
    }
    if (species == Species::BettaBulb) {
      width = 0.14F;
      ripple = 0.20F;
    }
    const auto start = base + (tip - base) * (species == Species::Sword ? 0.20F : 0.08F);
    stem(out, base, start);
    leaf(out, start, tip, width, ripple, n);
  }
  if (species == Species::JavaFern)
    stem(out, {-0.25F, 0.02F, 0}, {0.25F, 0.02F, 0}, 0.035F);
  if (species == Species::BettaBulb) {
    for (float sign : {-1.0F, 1.0F}) {
      const Vec3 top{sign * 0.45F, 2.0F, 0.12F};
      stem(out, {}, top);
      leaf(out, top, top + Vec3{sign * 0.42F, 0.08F, 0.04F}, 0.24F, 0.15F, sign);
    }
  }
  return out;
}
} // namespace
std::optional<Species> parse_species(std::string_view name) {
  for (std::size_t i = 0; i < species_ids.size(); ++i)
    if (name == species_ids[i])
      return static_cast<Species>(i);
  return std::nullopt;
}
std::string_view id(Species species) {
  const auto i = static_cast<std::size_t>(species);
  return species_ids[i < species_ids.size() ? i : 0];
}
const std::vector<Triangle> &mesh(Species species) {
  static const auto meshes = [] {
    std::array<std::vector<Triangle>, species_ids.size()> result;
    for (std::size_t i = 0; i < result.size(); ++i)
      result[i] = build(static_cast<Species>(i));
    return result;
  }();
  const auto i = static_cast<std::size_t>(species);
  return meshes[i < meshes.size() ? i : 0];
}
Placement place(float x, float y, float size, float depth, float camera_distance, float aspect) {
  constexpr float reference_camera_distance = 10.0F;
  const float z = -1.7F + depth * 1.2F;
  const float distance = camera_distance - z;
  const float half_y = std::tan(20 * pi / 180) * distance;
  return {{(x * 2 - 1) * half_y * aspect, (1 - y * 2) * half_y, z},
          size * distance / (reference_camera_distance - z)};
}

simulation::Vec3 sway(simulation::Vec3 p, float time, float phase, float amount) {
  const float flexibility = std::max(0.0F, p.y);
  p.x += std::sin(time * 0.9F + phase + p.y * 0.7F) * flexibility * flexibility * 0.035F * amount;
  p.z += std::sin(time * 0.7F + phase) * flexibility * 0.025F * amount;
  return p;
}
} // namespace bettabyte::plants
