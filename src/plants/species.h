#pragma once
#include "simulation/vector3.h"
#include <array>
#include <optional>
#include <string_view>
#include <vector>

namespace bettabyte::plants {
enum class Species {
  JavaFern,
  Anubias,
  Marimo,
  Cryptocoryne,
  WaterSprite,
  BettaBulb,
  Sword,
  Vallisneria,
  Count
};
inline constexpr std::array<std::string_view, 8> species_ids{
    "java-fern",    "anubias",    "marimo", "cryptocoryne",
    "water-sprite", "betta-bulb", "sword",  "vallisneria"};
inline constexpr std::array<const char *, 8> species_names{
    "Java Fern",    "Anubias",    "Marimo Moss Ball", "Cryptocoryne",
    "Water Sprite", "Betta Bulb", "Sword Plant",      "Vallisneria"};
std::optional<Species> parse_species(std::string_view id);
std::string_view id(Species species);
struct Triangle {
  simulation::Vec3 a, b, c;
  float shade = 1;
};
// Original, cached local geometry; no graphics API or reference images required.
const std::vector<Triangle> &mesh(Species species);
simulation::Vec3 sway(simulation::Vec3 point, float time, float phase, float amount);
struct Placement {
  simulation::Vec3 origin;
  float scale;
};
// Preserve projected placement and size when fish framing changes the camera distance.
Placement place(float x, float y, float size, float depth, float camera_distance, float aspect);
} // namespace bettabyte::plants
