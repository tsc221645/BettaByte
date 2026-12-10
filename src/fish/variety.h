#pragma once

#include "simulation/vector3.h"
#include <array>
#include <optional>
#include <string_view>

namespace bettabyte::fish {
inline constexpr float maximum_swim_pitch = 0.58F;
enum class Variety {
  Halfmoon,
  Crowntail,
  Plakat,
  Doubletail,
  Veiltail,
  ElephantEar,
  Alien,
  GiantPlakat,
  Count
};
enum class Pattern {
  Solid,
  Bicolor,
  Butterfly,
  Marble,
  Dalmatian,
  Multicolor,
  Orchid,
  Dragon,
  Pineapple,
  Count
};
inline constexpr std::array<std::string_view, 8> variety_ids{
    "halfmoon", "crowntail",    "plakat", "doubletail",
    "veiltail", "elephant-ear", "alien",  "giant-plakat"};
inline constexpr std::array<const char *, 8> variety_names{
    "Halfmoon", "Crowntail",    "Plakat", "Doubletail",
    "Veiltail", "Elephant Ear", "Alien",  "Giant Plakat"};
inline constexpr std::array<std::string_view, 9> pattern_ids{"solid",  "bicolor",   "butterfly",
                                                             "marble", "dalmatian", "multicolor",
                                                             "orchid", "dragon",    "pineapple"};
inline constexpr std::array<const char *, 9> pattern_names{"Solid",  "Bicolor",      "Butterfly",
                                                           "Marble", "Dalmatian",    "Multicolor",
                                                           "Orchid", "Dragon Scale", "Pineapple"};
std::optional<Variety> parse_variety(std::string_view id);
std::optional<Pattern> parse_pattern(std::string_view id);
std::string_view id(Variety variety);
std::string_view id(Pattern pattern);

struct Form {
  float body_length = 1, body_height = 1, body_width = 1, head = 1;
  float tail_length = 1.35F, tail_height = 1.12F, tail_sweep = 1.0F;
  float dorsal_height = 0.52F, anal_height = 0.71F, trailing = 0.42F;
  float pelvic_length = 1, pectoral_size = 1, flexibility = 1;
  bool crown = false, double_tail = false, veil = false, short_fin = false, alien = false;
};
Form form(Variety variety);
float body_lateral_offset(float x, float phase, float effort, float turn, float intensity);
// Local fin coordinates before body orientation/deformation. Inputs u/r lie in [0,1].
simulation::Vec3 tail_point(const Form &form, float u, float radius, float time, float phase,
                            float intensity);
simulation::Vec3 ribbon_point(const Form &form, float u, float radius, float sign, float time,
                              float phase, float intensity);
simulation::Vec3 envelope(Variety variety, bool elephant_ears);
} // namespace bettabyte::fish
