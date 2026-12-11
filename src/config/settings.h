#pragma once

#include "fish/variety.h"
#include "plants/species.h"
#include <filesystem>
#include <string>
#include <vector>

namespace bettabyte::config {
inline constexpr int clock_style_count = 6;
struct Rgb {
  int r = 99, g = 191, b = 244;
  bool operator==(const Rgb &) const = default;
};
struct Settings {
  struct Fish {
    bettabyte::fish::Variety variety = bettabyte::fish::Variety::Halfmoon;
    bettabyte::fish::Pattern color_pattern = bettabyte::fish::Pattern::Bicolor;
    bool elephant_ears = false;
    bool mystery_mode = false;
    float metallic = 0.3F;
    float size = 0.75F, speed = 1.0F, activity = 0.65F, animation = 1.0F, pattern = 0.7F;
    float rest_min = 1.0F, rest_max = 4.0F;
    float vertical_activity = 0.8F;
    float roaming = 0.9F;
    Rgb body{}, fins{60, 133, 241};
    Rgb accent{224, 214, 241};
    bool operator==(const Fish &) const = default;
  } fish;
  struct Plant {
    plants::Species species = plants::Species::JavaFern;
    float x = 0.2F, y = 0.92F, size = 0.8F, depth = 0.35F;
    bool operator==(const Plant &) const = default;
  };
  struct Plants {
    bool enabled = true;
    float sway = 0.65F;
    std::vector<Plant> items;
    bool operator==(const Plants &) const = default;
  } plants;
  struct Ascii {
    int cell_size = 5;
    float brightness = 1.45F, contrast = 1.0F;
    bool monochrome = false;
    Rgb tint{151, 244, 206};
    bool operator==(const Ascii &) const = default;
  } ascii;
  struct Clock {
    bool enabled = true, format24 = false, seconds = true, am_pm = true, reserve_space = true;
    int position = 0;
    bool date = false;
    int style = 0; // ASCII digital, compact, seven-segment, analog, beveled, pixel.
    float scale = 1.0F;
    Rgb primary{151, 244, 206}, secondary{103, 189, 224};
    bool operator==(const Clock &) const = default;
  } clock;
  struct Display {
    float menu_opacity = 0.55F;
    Rgb background{0, 0, 0};
    int fps = 60, internal_height = 540;
    int monitor = -1; // -1 keeps automatic window placement; otherwise zero-based.
    bool span_monitors = false;
    bool operator==(const Display &) const = default;
  } display;
  bool operator==(const Settings &) const = default;
};

struct LoadResult {
  Settings settings{};
  std::string message;
  bool valid = true;
};
std::filesystem::path user_settings_path();
// Restrict profile names to portable filename characters; never accept paths.
std::filesystem::path profile_settings_path(const std::string &name);
LoadResult load(const std::filesystem::path &path, bool required = false);
bool save(const std::filesystem::path &path, const Settings &settings, std::string &error);
void validate(Settings &settings);
} // namespace bettabyte::config
