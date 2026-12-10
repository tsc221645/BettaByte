#include "rendering/plants.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <raylib.h>

namespace bettabyte::rendering {
void draw_plants(const config::Settings::Plants &settings, float camera_distance, float aspect,
                 float time) {
  if (!settings.enabled)
    return;
  constexpr std::array<Color, 8> colors{{{91, 170, 63, 255},
                                         {46, 132, 69, 255},
                                         {75, 163, 48, 255},
                                         {141, 140, 64, 255},
                                         {133, 201, 80, 255},
                                         {116, 181, 72, 255},
                                         {76, 163, 80, 255},
                                         {57, 149, 79, 255}}};
  for (std::size_t i = 0; i < settings.items.size(); ++i) {
    const auto &plant = settings.items[i];
    const auto placement =
        plants::place(plant.x, plant.y, plant.size, plant.depth, camera_distance, aspect);
    const auto species = static_cast<std::size_t>(plant.species);
    const auto base = colors[species < colors.size() ? species : 0];
    auto vertex = [&](simulation::Vec3 point) {
      point = plants::sway(point, time, static_cast<float>(i) * 2.4F, settings.sway);
      const auto p = placement.origin + point * placement.scale;
      return Vector3{p.x, p.y, p.z};
    };
    for (const auto &t : plants::mesh(plant.species)) {
      auto channel = [&](unsigned char c) {
        return static_cast<unsigned char>(
            std::clamp(static_cast<float>(c) * t.shade, 0.0F, 255.0F));
      };
      const Color ink{channel(base.r), channel(base.g), channel(base.b), 255};
      const auto a = vertex(t.a), b = vertex(t.b), c = vertex(t.c);
      DrawTriangle3D(a, b, c, ink);
      DrawTriangle3D(c, b, a, ink);
    }
  }
}
} // namespace bettabyte::rendering
