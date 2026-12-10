#include "core/application.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <raylib.h>
#include <string_view>

#include "config/settings.h"
#include "rendering/ascii_renderer.h"
#include "rendering/betta.h"
#include "rendering/capture.h"
#include "rendering/plants.h"
#include "simulation/fish_simulation.h"
#include "ui/clock.h"
#include "ui/settings_panel.h"

namespace bettabyte {
int Application::run(int argc, char **argv) const {
  auto settings_path = config::user_settings_path();
  std::filesystem::path preset;
  std::filesystem::path capture_path;
  double capture_seconds = 12;
  unsigned int seed = 1337;
  bool capture_settings = false;
  auto parse_number = [](std::string_view value, auto &number) {
    const auto result = std::from_chars(value.data(), value.data() + value.size(), number);
    return result.ec == std::errc{} && result.ptr == value.data() + value.size() &&
           std::isfinite(static_cast<double>(number));
  };
  for (int i = 1; i < argc; ++i) {
    const std::string_view argument = argv[i];
    if ((argument == "--config" || argument == "--preset" || argument == "--capture") &&
        i + 1 < argc) {
      const auto value = std::filesystem::path(argv[++i]);
      if (argument == "--config")
        settings_path = value;
      else if (argument == "--capture")
        capture_path = value;
      else
        preset = value.has_extension()
                     ? value
                     : std::filesystem::path("presets") / (value.string() + ".json");
    } else if (argument == "--capture-at" && i + 1 < argc) {
      if (!parse_number(argv[++i], capture_seconds) || capture_seconds < 0 ||
          capture_seconds > 600) {
        std::cerr << "--capture-at expects seconds between 0 and 600.\n";
        return 2;
      }
    } else if (argument == "--seed" && i + 1 < argc) {
      if (!parse_number(argv[++i], seed)) {
        std::cerr << "--seed expects an unsigned integer.\n";
        return 2;
      }
    } else if (argument == "--capture-settings")
      capture_settings = true;
    else {
      std::cerr << "Usage: bettabyte [--config path.json] [--preset name-or-path.json] [--seed N]\n"
                   "                 [--capture output.png] [--capture-at seconds] "
                   "[--capture-settings]\n";
      return 2;
    }
  }
  if (capture_path.empty())
    if (const auto *legacy = std::getenv("BETTABYTE_CAPTURE"))
      capture_path = legacy;
  if (!capture_path.empty() && capture_path.extension() != ".png") {
    std::cerr << "Capture output must have a .png extension.\n";
    return 2;
  }
  const bool capturing = !capture_path.empty();
  const auto loaded = config::load(preset.empty() ? settings_path : preset, !preset.empty());
  auto settings = loaded.settings;
  if (!loaded.message.empty())
    std::cerr << "Configuration: " << loaded.message << '\n';
  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
  InitWindow(1280, 720, "BettaByte");
  if (!IsWindowReady())
    return 1;
  SetWindowMinSize(800, 720);
  SetExitKey(KEY_NULL);
  SetTargetFPS(capturing ? 0 : settings.display.fps);
  // Closing a diagnostic window before it exports a frame is a failed capture.
  int exit_code = capturing ? 1 : 0;
  {
    rendering::AsciiRenderer ascii(960, 540, 256, 120);
    simulation::FishSimulation simulation(seed);
    ui::SettingsPanel panel;
    panel.message = loaded.message;
    if (capture_settings || std::getenv("BETTABYTE_SETTINGS_PREVIEW"))
      panel.toggle(settings);
    Camera3D camera{{0, 0, 10}, {0, 0, 0}, {0, 1, 0}, 40, CAMERA_PERSPECTIVE};
    double accumulator = 0;
    constexpr double step = 1.0 / 60.0;
    int frame = 0, last_fps = settings.display.fps;
    bool primed = false;
    std::string capture_notice;
    float notice_time = 0;
    while (!WindowShouldClose()) {
      if (IsKeyPressed(KEY_ESCAPE))
        panel.toggle(settings);
      if (!capturing && last_fps != settings.display.fps) {
        last_fps = settings.display.fps;
        SetTargetFPS(last_fps);
      }
      const int width = GetScreenWidth(), height = GetScreenHeight();
      const float aspect = static_cast<float>(width) / static_cast<float>(std::max(1, height));
      const auto envelope = fish::envelope(settings.fish.variety, settings.fish.elephant_ears);
      const float depth_extent =
          settings.fish.mystery_mode ? std::max(envelope.x, envelope.z) : envelope.z;
      float clock_fraction = 0;
      if (settings.clock.enabled && settings.clock.reserve_space) {
        const auto bounds = ui::clock_bounds(settings.clock, width, height);
        clock_fraction =
            std::clamp((bounds.height + 36.0F) / static_cast<float>(height), 0.0F, 0.65F);
      }
      // Include protruding pectorals in the nearest-depth estimate. Zoom out only
      // when a large form or clock would leave no safe swimming area.
      const float near_depth = 9.2F - envelope.z * settings.fish.size;
      const float half_height =
          std::max({std::tan(20.0F * DEG2RAD) * near_depth,
                    (envelope.y * settings.fish.size + 0.85F) / (1 - clock_fraction),
                    (envelope.x * settings.fish.size + 0.4F) / aspect});
      camera.position.z =
          half_height / std::tan(20.0F * DEG2RAD) + 0.8F + depth_extent * settings.fish.size;
      const float scene_distance = camera.position.z;
      const float horizontal =
          std::max(0.25F, half_height * aspect - envelope.x * settings.fish.size - 0.15F);
      float bottom = -half_height + envelope.y * settings.fish.size + 0.15F;
      float top = half_height - envelope.y * settings.fish.size - 0.15F;
      if (settings.clock.enabled && settings.clock.reserve_space) {
        const auto bounds = ui::clock_bounds(settings.clock, width, height);
        const float reserve =
            (bounds.height + 36.0F) / static_cast<float>(height) * half_height * 2;
        if (settings.clock.position == 3)
          bottom += reserve;
        else
          top -= reserve;
      }
      if (top - bottom < 0.3F) {
        const float middle = (top + bottom) * 0.5F;
        bottom = middle - 0.15F;
        top = middle + 0.15F;
      }
      simulation.configure(settings.fish, {-horizontal, bottom, -0.8F}, {horizontal, top, 0.8F});
      if (capturing && !primed) {
        const auto steps = static_cast<int>(std::llround(capture_seconds / step));
        for (int i = 0; i < steps; ++i)
          simulation.update(static_cast<float>(step));
        primed = true;
      }
      if (!capturing)
        accumulator += std::min(static_cast<double>(GetFrameTime()), 0.25);
      while (accumulator >= step) {
        simulation.update(static_cast<float>(step));
        accumulator -= step;
      }
      // Follow the actual simulated fish into the clear area during color editing.
      // Only the inspection camera moves; simulation state and animation continue.
      float look_x = 0, look_y = 0;
      if (panel.editing_color()) {
        const float clear_width = std::max(200.0F, static_cast<float>(width) - 552.0F);
        const float fit =
            envelope.x * settings.fish.size * static_cast<float>(width) / (clear_width * 0.85F);
        camera.position.z =
            std::max(camera.position.z, 0.8F + fit / (std::tan(20.0F * DEG2RAD) * aspect));
        const auto position = simulation.fish().position;
        const float view_height = std::tan(20.0F * DEG2RAD) * (camera.position.z - position.z);
        look_x = position.x + view_height * aspect * (1 - clear_width / static_cast<float>(width));
        look_y = position.y + view_height * 0.1F;
      }
      const float blend = 1 - std::exp(-8 * (capturing ? static_cast<float>(step)
                                                       : std::min(GetFrameTime(), 0.25F)));
      camera.position.x += (look_x - camera.position.x) * blend;
      camera.position.y += (look_y - camera.position.y) * blend;
      camera.target.x = camera.position.x;
      camera.target.y = camera.position.y;
      ascii.configure(settings, width, height);
      ascii.begin_scene();
      ClearBackground(BLACK);
      BeginMode3D(camera);
      rendering::draw_plants(settings.plants, scene_distance, aspect,
                             simulation.fish().animation_time);
      rendering::draw_betta(simulation.fish(), settings.fish);
      EndMode3D();
      ascii.end_scene();
      BeginDrawing();
      ClearBackground(BLACK);
      ascii.draw();
      ui::draw_clock(settings.clock);
      DrawText(panel.editing_color() ? "Color preview | ESC cancel"
                                     : "ESC settings | F12 screenshot",
               18, height - 24, 12, {82, 136, 132, 255});
      panel.draw(settings, settings_path);
      if (notice_time > 0) {
        DrawText(capture_notice.c_str(), 18, height - 45, 12, {154, 231, 207, 255});
        notice_time -= GetFrameTime();
      }
      EndDrawing();
      if (!capturing && IsKeyPressed(KEY_F12)) {
        const auto destination = rendering::personal_capture_path();
        std::string error;
        capture_notice = rendering::save_capture(destination, error)
                             ? "Screenshot saved: " + destination.string()
                             : error;
        notice_time = 4;
      }
      if (capturing && ++frame == 30) {
        std::string error;
        if (!rendering::save_capture(capture_path, error)) {
          std::cerr << error << '\n';
          exit_code = 1;
          break;
        }
        std::cout << "Captured " << capture_path.string() << " at " << capture_seconds
                  << " simulated seconds, seed " << seed << '\n';
        exit_code = 0;
        break;
      }
    }
  }
  CloseWindow();
  return exit_code;
}
} // namespace bettabyte
