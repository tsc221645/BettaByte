#include "config/settings.h"
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
void check(bool condition, const char *message) {
  if (!condition)
    throw std::runtime_error(message);
}
} // namespace
int main() {
  namespace cfg = bettabyte::config;
  const auto directory =
      std::filesystem::temp_directory_path() /
      ("bettabyte-config-test-" +
       std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  if (!std::filesystem::create_directory(directory))
    return 1;
  struct Cleanup {
    std::filesystem::path path;
    ~Cleanup() {
      std::error_code ignored;
      std::filesystem::remove_all(path, ignored);
    }
  } cleanup{directory};
  try {
    const auto file = directory / "settings.json";
    cfg::Settings crowded;
    crowded.display.monitor = 999;
    crowded.plants.items.resize(40);
    cfg::validate(crowded);
    check(crowded.display.monitor == 63, "Invalid monitor index was not bounded");
    check(crowded.plants.items.size() == 24, "Plant instance limit was not enforced");
    check(cfg::load(file).settings == cfg::Settings{}, "Missing file must use defaults");
    cfg::Settings expected;
    check(cfg::profile_settings_path("../outside").empty(), "Profile allowed path traversal");
    check(cfg::profile_settings_path("").empty(), "Empty profile was accepted");
    for (const auto *reserved : {"CON", "nul", "PRN", "AuX", "COM1", "lpt9"})
      check(cfg::profile_settings_path(reserved).empty(), "Windows device profile was accepted");
    check(cfg::profile_settings_path("monitor-2").filename() == "monitor-2.json",
          "Profile path was not isolated");
    expected.display.monitor = 2;
    expected.display.span_monitors = true;
    expected.clock.format24 = true;
    expected.clock.position = 3;
    expected.clock.style = 3;
    expected.clock.seconds = false;
    expected.clock.date = true;
    expected.fish.size = 0.55F;
    expected.fish.vertical_activity = 0.9F;
    expected.fish.mystery_mode = true;
    expected.plants.sway = 0.25F;
    expected.plants.enabled = false;
    for (std::size_t i = 0; i < bettabyte::plants::species_ids.size(); ++i)
      expected.plants.items.push_back(
          {static_cast<bettabyte::plants::Species>(i), 0.3F, 0.9F, 1.2F, 0.4F});
    expected.fish.roaming = 0.35F;
    expected.display.menu_opacity = 0.35F;
    expected.fish.body = {200, 40, 90};
    expected.fish.variety = bettabyte::fish::Variety::Alien;
    expected.fish.color_pattern = bettabyte::fish::Pattern::Marble;
    expected.fish.accent = {70, 180, 120};
    expected.fish.elephant_ears = true;
    expected.fish.metallic = 0.85F;
    expected.ascii.contrast = 1.7F;
    std::string error;
    check(cfg::save(file, expected, error), "Save failed");
    auto loaded = cfg::load(file);
    check(loaded.valid && loaded.settings == expected, "Round trip changed settings");
    expected.clock.position = 1;
    check(cfg::save(file, expected, error), "Atomic replacement failed");
    check(cfg::load(file).settings == expected, "Replacement did not persist");
    check(!std::filesystem::exists(file.string() + ".tmp"), "Temporary file left behind");
    {
      std::ofstream stream(file);
      stream << R"({"schema_version":1,"fish":{"size":0.5},"clock":{"enabled":false}})";
    }
    loaded = cfg::load(file);
    check(loaded.valid && loaded.settings.fish.size == 0.5F && !loaded.settings.clock.enabled,
          "Partial configuration failed");
    check(loaded.settings.ascii == cfg::Settings{}.ascii, "Missing section lost defaults");
    check(loaded.settings.display.monitor == -1, "Old configuration forced monitor placement");
    check(loaded.settings.fish.roaming == 0.9F, "Older configuration lost roaming default");
    {
      std::ofstream stream(file);
      stream << R"({"fish":{"roaming":4}})";
    }
    check(cfg::load(file).settings.fish.roaming == 1, "Roaming was not clamped");
    check(loaded.settings.clock.style == 0,
          "Older configuration must retain the default clock style");
    check(!loaded.settings.clock.date, "Older configuration unexpectedly enabled the date");
    check(!loaded.settings.fish.mystery_mode && loaded.settings.plants.items.empty(),
          "Old configuration enabled new features");
    {
      std::ofstream stream(file);
      stream
          << R"({"plants":{"items":[{"species":"invalid"},{"species":"marimo","x":9,"y":-1,"size":99,"depth":9},42]}})";
    }
    const auto plants_loaded = cfg::load(file);
    check(plants_loaded.valid && !plants_loaded.message.empty() &&
              plants_loaded.settings.plants.items.size() == 1 &&
              plants_loaded.settings.plants.items[0].x == 1 &&
              plants_loaded.settings.plants.items[0].y == 0 &&
              plants_loaded.settings.plants.items[0].size == 2 &&
              plants_loaded.settings.plants.items[0].depth == 1,
          "Plant validation failed");
    check(loaded.settings.fish.variety == bettabyte::fish::Variety::Halfmoon &&
              loaded.settings.fish.color_pattern == bettabyte::fish::Pattern::Bicolor,
          "Old fish configuration lost defaults");
    for (int variety = 0; variety < static_cast<int>(bettabyte::fish::Variety::Count); ++variety)
      for (int pattern = 0; pattern < static_cast<int>(bettabyte::fish::Pattern::Count);
           ++pattern) {
        expected.fish.variety = static_cast<bettabyte::fish::Variety>(variety);
        expected.fish.color_pattern = static_cast<bettabyte::fish::Pattern>(pattern);
        check(cfg::save(file, expected, error), "Appearance save failed");
        check(cfg::load(file).settings == expected, "Appearance round trip failed");
      }
    {
      std::ofstream stream(file);
      stream << R"({"fish":{"variety":"unknown","color_pattern":42,"metallic":99}})";
    }
    loaded = cfg::load(file);
    check(loaded.valid && !loaded.message.empty() &&
              loaded.settings.fish.variety == bettabyte::fish::Variety::Halfmoon &&
              loaded.settings.fish.color_pattern == bettabyte::fish::Pattern::Bicolor &&
              loaded.settings.fish.metallic == 1,
          "Invalid appearance IDs did not recover");
    for (int style = 0; style < cfg::clock_style_count; ++style) {
      expected.clock.style = style;
      check(cfg::save(file, expected, error), "Style save failed");
      check(cfg::load(file).settings.clock.style == style, "Style round trip failed");
    }
    {
      std::ofstream stream(file);
      stream << R"({"clock":{"style":99}})";
    }
    check(cfg::load(file).settings.clock.style == cfg::clock_style_count - 1,
          "Invalid clock style was not clamped");
    {
      std::ofstream stream(file);
      stream
          << R"({"fish":{"size":99,"rest_min":8,"rest_max":1,"body_color":"oops"},"clock":{"seconds":"yes"},"ascii":{"cell_size":3.5}})";
    }
    loaded = cfg::load(file);
    check(loaded.valid && !loaded.message.empty(), "Invalid fields must produce diagnostics");
    check(loaded.settings.fish.size == 1.1F && loaded.settings.fish.rest_max == 8,
          "Range validation failed");
    check(loaded.settings.clock.seconds && loaded.settings.ascii.cell_size == 5,
          "Type validation failed");
    for (const auto *invalid :
         {"[1,2]", "{bad json}", "{\"schema_version\":99}", "{\"fish\":{\"size\":1e999}}"}) {
      {
        std::ofstream stream(file);
        stream << invalid;
      }
      loaded = cfg::load(file);
      check(!loaded.valid && loaded.settings == cfg::Settings{},
            "Invalid file must recover with defaults");
    }
    {
      std::ofstream stream(file);
      stream << std::string(65537, ' ');
    }
    check(!cfg::load(file).valid, "Oversized file accepted");
    {
      std::ofstream stream(file);
      stream << "{\"unknown\":" << std::string(10000, '[') << '0' << std::string(10000, ']') << '}';
    }
    const auto deep = cfg::load(file);
    check(!deep.valid && deep.settings == cfg::Settings{} &&
              deep.message.find("nesting") != std::string::npos,
          "Deeply nested configuration was not rejected safely");
    {
      std::ofstream stream(directory / "blocked");
      stream << "not a directory";
    }
    check(!cfg::save(directory / "blocked" / "settings.json", expected, error) && !error.empty(),
          "Write failure must be reported");
    std::cout << "Configuration validation, recovery, round trip, and atomic replacement passed.\n";
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
