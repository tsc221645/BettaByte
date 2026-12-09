#include "core/application.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <raylib.h>
#include <string_view>

#include "config/settings.h"
#include "rendering/ascii_renderer.h"
#include "rendering/betta.h"
#include "simulation/fish_simulation.h"
#include "ui/clock.h"
#include "ui/settings_panel.h"

namespace bettabyte {
int Application::run(int argc, char **argv) const {
  auto settings_path = config::user_settings_path();
  std::filesystem::path preset;
  for (int i = 1; i < argc; ++i) {
    const std::string_view argument = argv[i];
    if ((argument == "--config" || argument == "--preset") && i + 1 < argc) {
      const auto value = std::filesystem::path(argv[++i]);
      if (argument == "--config")
        settings_path = value;
      else
        preset = value.has_extension()
                     ? value
                     : std::filesystem::path("presets") / (value.string() + ".json");
    } else {
      std::cerr << "Usage: bettabyte [--config path.json] [--preset name-or-path.json]\n";
      return 2;
    }
  }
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
  SetTargetFPS(settings.display.fps);
  {
    rendering::AsciiRenderer ascii(960, 540, 256, 120);
    simulation::FishSimulation simulation(1337U);
    ui::SettingsPanel panel;
    panel.message = loaded.message;
    if (std::getenv("BETTABYTE_SETTINGS_PREVIEW"))
      panel.toggle(settings);
    Camera3D camera{{0, 0, 10}, {0, 0, 0}, {0, 1, 0}, 40, CAMERA_PERSPECTIVE};
    double accumulator = 0;
    constexpr double step = 1.0 / 60.0;
    int frame = 0, last_fps = settings.display.fps;
    const char *capture = std::getenv("BETTABYTE_CAPTURE");
    while (!WindowShouldClose()) {
      if (IsKeyPressed(KEY_ESCAPE))
        panel.toggle(settings);
      if (last_fps != settings.display.fps) {
        last_fps = settings.display.fps;
        SetTargetFPS(last_fps);
      }
      const int width = GetScreenWidth(), height = GetScreenHeight();
      const float aspect = static_cast<float>(width) / static_cast<float>(std::max(1, height));
      // Conservative full-fish envelope at the closest permitted depth, including fins.
      const float half_height = std::tan(20.0F * DEG2RAD) * 9.2F;
      const float horizontal =
          std::max(0.25F, half_height * aspect - 2.55F * settings.fish.size - 0.15F);
      float bottom = -half_height + 1.9F * settings.fish.size + 0.15F;
      float top = half_height - 1.9F * settings.fish.size - 0.15F;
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
      accumulator += std::min(static_cast<double>(GetFrameTime()), 0.25);
      while (accumulator >= step) {
        simulation.update(static_cast<float>(step));
        accumulator -= step;
      }
      ascii.configure(settings, width, height);
      ascii.begin_scene();
      ClearBackground(BLACK);
      BeginMode3D(camera);
      rendering::draw_betta(simulation.fish(), settings.fish);
      EndMode3D();
      ascii.end_scene();
      BeginDrawing();
      ClearBackground(BLACK);
      ascii.draw();
      ui::draw_clock(settings.clock);
      DrawText("ESC  ajustes", 18, height - 24, 12, {82, 136, 132, 255});
      panel.draw(settings, settings_path);
      EndDrawing();
      if (capture && ++frame == 30) {
        TakeScreenshot(capture);
        break;
      }
    }
  }
  CloseWindow();
  return 0;
}
} // namespace bettabyte
