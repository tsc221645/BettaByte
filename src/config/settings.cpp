#include "config/settings.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <nlohmann/json.hpp>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace bettabyte::config {
namespace {
using nlohmann::json;
std::string hex(Rgb c) {
  std::ostringstream s;
  s << '#' << std::hex << std::setfill('0') << std::setw(2) << c.r << std::setw(2) << c.g
    << std::setw(2) << c.b;
  return s.str();
}
void read_color(const json &object, const char *key, Rgb &value, bool &repaired) {
  if (!object.contains(key))
    return;
  if (!object[key].is_string()) {
    repaired = true;
    return;
  }
  const auto text = object[key].get<std::string>();
  if (text.size() != 7 || text[0] != '#' ||
      text.find_first_not_of("0123456789abcdefABCDEF", 1) != std::string::npos) {
    repaired = true;
    return;
  }
  value = {std::stoi(text.substr(1, 2), nullptr, 16), std::stoi(text.substr(3, 2), nullptr, 16),
           std::stoi(text.substr(5, 2), nullptr, 16)};
}
template <class T> void read(const json &object, const char *key, T &value, bool &repaired) {
  if (!object.contains(key))
    return;
  const auto &entry = object[key];
  if constexpr (std::is_same_v<T, bool>) {
    if (entry.is_boolean())
      value = entry.get<bool>();
    else
      repaired = true;
  } else {
    if (!entry.is_number()) {
      repaired = true;
      return;
    }
    const double number = entry.get<double>();
    if (!std::isfinite(number) || number < -100000 || number > 100000 ||
        (std::is_integral_v<T> && std::floor(number) != number)) {
      repaired = true;
      return;
    }
    value = static_cast<T>(number);
  }
}
} // namespace

void validate(Settings &s) {
  auto range = [](float &v, float lo, float hi, float fallback) {
    v = std::isfinite(v) ? std::clamp(v, lo, hi) : fallback;
  };
  range(s.fish.size, 0.35F, 1.1F, 0.75F);
  range(s.fish.speed, 0.3F, 2.0F, 1.0F);
  range(s.fish.activity, 0.0F, 1.0F, 0.65F);
  range(s.fish.animation, 0.0F, 2.0F, 1.0F);
  range(s.fish.pattern, 0.0F, 1.0F, 0.7F);
  range(s.fish.metallic, 0.0F, 1.0F, 0.3F);
  if (static_cast<unsigned int>(s.fish.variety) >=
      static_cast<unsigned int>(bettabyte::fish::Variety::Count))
    s.fish.variety = bettabyte::fish::Variety::Halfmoon;
  if (static_cast<unsigned int>(s.fish.color_pattern) >=
      static_cast<unsigned int>(bettabyte::fish::Pattern::Count))
    s.fish.color_pattern = bettabyte::fish::Pattern::Bicolor;
  range(s.fish.rest_min, 0.5F, 10.0F, 1.0F);
  range(s.fish.vertical_activity, 0.0F, 1.0F, 0.65F);
  range(s.fish.roaming, 0.0F, 1.0F, 0.9F);
  range(s.fish.rest_max, s.fish.rest_min, 15.0F, 4.0F);
  range(s.ascii.brightness, 0.5F, 2.5F, 1.45F);
  range(s.ascii.contrast, 0.5F, 2.0F, 1.0F);
  s.ascii.cell_size = std::clamp(s.ascii.cell_size, 3, 12);
  range(s.clock.scale, 0.6F, 1.6F, 1.0F);
  s.clock.position = std::clamp(s.clock.position, 0, 3);
  s.clock.style = std::clamp(s.clock.style, 0, 3);
  s.display.fps = std::clamp(s.display.fps, 15, 120);
  range(s.display.menu_opacity, 0.2F, 0.9F, 0.55F);
  s.display.internal_height = std::clamp(s.display.internal_height, 180, 1080);
  for (auto *c : {&s.fish.body, &s.fish.fins, &s.fish.accent, &s.ascii.tint, &s.clock.primary,
                  &s.clock.secondary, &s.display.background}) {
    c->r = std::clamp(c->r, 0, 255);
    c->g = std::clamp(c->g, 0, 255);
    c->b = std::clamp(c->b, 0, 255);
  }
}

std::filesystem::path user_settings_path() {
#ifdef _WIN32
  if (const auto *root = std::getenv("APPDATA"))
    return std::filesystem::path(root) / "BettaByte" / "settings.json";
#else
  if (const auto *root = std::getenv("XDG_CONFIG_HOME");
      root && std::filesystem::path(root).is_absolute())
    return std::filesystem::path(root) / "bettabyte" / "settings.json";
  if (const auto *root = std::getenv("HOME"))
    return std::filesystem::path(root) / ".config" / "bettabyte" / "settings.json";
#endif
  return std::filesystem::temp_directory_path() / "bettabyte" / "settings.json";
}

LoadResult load(const std::filesystem::path &path, bool required) {
  LoadResult result;
  try {
    if (!std::filesystem::exists(path)) {
      if (required)
        throw std::runtime_error("Configuration file not found");
      return result;
    }
    if (std::filesystem::file_size(path) > 65536)
      throw std::runtime_error("Configuration exceeds 64 KiB");
    std::ifstream input(path);
    const auto root = json::parse(input);
    if (!root.is_object())
      throw std::runtime_error("Expected a JSON object");
    if (root.contains("schema_version") && root["schema_version"] != 1)
      throw std::runtime_error("Unsupported schema_version; expected 1");
    bool repaired = false;
    auto section = [&](const char *name) {
      if (!root.contains(name))
        return json::object();
      if (!root[name].is_object()) {
        repaired = true;
        return json::object();
      }
      return root[name];
    };
    auto &s = result.settings;
    const auto fish = section("fish"), ascii = section("ascii"), clock = section("clock"),
               display = section("display");
    read(fish, "size", s.fish.size, repaired);
    read(fish, "speed", s.fish.speed, repaired);
    read(fish, "activity", s.fish.activity, repaired);
    read(fish, "animation", s.fish.animation, repaired);
    read(fish, "pattern", s.fish.pattern, repaired);
    read(fish, "metallic", s.fish.metallic, repaired);
    read(fish, "elephant_ears", s.fish.elephant_ears, repaired);
    if (fish.contains("variety")) {
      const auto parsed = fish["variety"].is_string()
                              ? bettabyte::fish::parse_variety(fish["variety"].get<std::string>())
                              : std::nullopt;
      if (parsed)
        s.fish.variety = *parsed;
      else
        repaired = true;
    }
    if (fish.contains("color_pattern")) {
      const auto parsed =
          fish["color_pattern"].is_string()
              ? bettabyte::fish::parse_pattern(fish["color_pattern"].get<std::string>())
              : std::nullopt;
      if (parsed)
        s.fish.color_pattern = *parsed;
      else
        repaired = true;
    }
    read(fish, "rest_min", s.fish.rest_min, repaired);
    read(fish, "vertical_activity", s.fish.vertical_activity, repaired);
    read(fish, "roaming", s.fish.roaming, repaired);
    read(fish, "rest_max", s.fish.rest_max, repaired);
    read_color(fish, "body_color", s.fish.body, repaired);
    read_color(fish, "fin_color", s.fish.fins, repaired);
    read_color(fish, "accent_color", s.fish.accent, repaired);
    read(ascii, "cell_size", s.ascii.cell_size, repaired);
    read(ascii, "brightness", s.ascii.brightness, repaired);
    read(ascii, "contrast", s.ascii.contrast, repaired);
    read(ascii, "monochrome", s.ascii.monochrome, repaired);
    read_color(ascii, "tint", s.ascii.tint, repaired);
    read(clock, "enabled", s.clock.enabled, repaired);
    read(clock, "format24", s.clock.format24, repaired);
    read(clock, "seconds", s.clock.seconds, repaired);
    read(clock, "am_pm", s.clock.am_pm, repaired);
    read(clock, "reserve_space", s.clock.reserve_space, repaired);
    read(clock, "position", s.clock.position, repaired);
    read(clock, "style", s.clock.style, repaired);
    read(clock, "scale", s.clock.scale, repaired);
    read_color(clock, "primary", s.clock.primary, repaired);
    read_color(clock, "secondary", s.clock.secondary, repaired);
    read(display, "fps", s.display.fps, repaired);
    read(display, "menu_opacity", s.display.menu_opacity, repaired);
    read(display, "internal_height", s.display.internal_height, repaired);
    read_color(display, "background", s.display.background, repaired);
    // Compatibility with the starter preset's performance and aquarium sections.
    const auto performance = section("performance"), aquarium = section("aquarium");
    if (!display.contains("fps"))
      read(performance, "target_fps", s.display.fps, repaired);
    if (!display.contains("background"))
      read_color(aquarium, "background", s.display.background, repaired);
    const auto before = s;
    validate(s);
    if (repaired || before != s)
      result.message = "Some invalid settings were replaced or clamped.";
  } catch (const std::exception &e) {
    result.settings = Settings{};
    result.valid = false;
    result.message = e.what();
  }
  return result;
}

bool save(const std::filesystem::path &path, const Settings &input, std::string &error) {
  error.clear();
  auto s = input;
  validate(s);
  const json root = {{"schema_version", 1},
                     {"fish",
                      {{"size", s.fish.size},
                       {"variety", std::string(bettabyte::fish::id(s.fish.variety))},
                       {"color_pattern", std::string(bettabyte::fish::id(s.fish.color_pattern))},
                       {"elephant_ears", s.fish.elephant_ears},
                       {"metallic", s.fish.metallic},
                       {"accent_color", hex(s.fish.accent)},
                       {"speed", s.fish.speed},
                       {"activity", s.fish.activity},
                       {"animation", s.fish.animation},
                       {"pattern", s.fish.pattern},
                       {"rest_min", s.fish.rest_min},
                       {"vertical_activity", s.fish.vertical_activity},
                       {"roaming", s.fish.roaming},
                       {"rest_max", s.fish.rest_max},
                       {"body_color", hex(s.fish.body)},
                       {"fin_color", hex(s.fish.fins)}}},
                     {"ascii",
                      {{"cell_size", s.ascii.cell_size},
                       {"brightness", s.ascii.brightness},
                       {"contrast", s.ascii.contrast},
                       {"monochrome", s.ascii.monochrome},
                       {"tint", hex(s.ascii.tint)}}},
                     {"clock",
                      {{"enabled", s.clock.enabled},
                       {"format24", s.clock.format24},
                       {"seconds", s.clock.seconds},
                       {"am_pm", s.clock.am_pm},
                       {"reserve_space", s.clock.reserve_space},
                       {"position", s.clock.position},
                       {"style", s.clock.style},
                       {"scale", s.clock.scale},
                       {"primary", hex(s.clock.primary)},
                       {"secondary", hex(s.clock.secondary)}}},
                     {"display",
                      {{"fps", s.display.fps},
                       {"menu_opacity", s.display.menu_opacity},
                       {"internal_height", s.display.internal_height},
                       {"background", hex(s.display.background)}}}};
  auto temporary = path;
  temporary += ".tmp";
  try {
    if (!path.parent_path().empty())
      std::filesystem::create_directories(path.parent_path());
    {
      std::ofstream stream(temporary, std::ios::trunc);
      stream << root.dump(2) << '\n';
      stream.flush();
      if (!stream)
        throw std::runtime_error("Could not write temporary configuration");
    }
#ifdef _WIN32
    if (!MoveFileExW(temporary.c_str(), path.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
      throw std::runtime_error("Could not replace configuration (Windows error " +
                               std::to_string(GetLastError()) + ")");
#else
    std::filesystem::rename(temporary, path);
#endif
    return true;
  } catch (const std::exception &e) {
    error = e.what();
    std::error_code ignored;
    std::filesystem::remove(temporary, ignored);
    return false;
  }
}
} // namespace bettabyte::config
