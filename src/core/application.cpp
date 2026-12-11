#include "core/application.h"
#include "core/desktop_layout.h"
#include "core/resources.h"
#include "core/screensaver.h"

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
  bool screensaver = false;
  bool wallpaper = false;
  bool span_requested = false;
  bool screensaver_child = false, explicit_config = false;
  int monitor_override = -1;
  std::string profile_name;
  std::uintptr_t preview_parent = 0;
  auto parse_number = [](std::string_view value, auto &number) {
    const auto result = std::from_chars(value.data(), value.data() + value.size(), number);
    return result.ec == std::errc{} && result.ptr == value.data() + value.size() &&
           std::isfinite(static_cast<double>(number));
  };
  for (int i = 1; i < argc; ++i) {
    const std::string_view argument = argv[i];
    if (argument == "--span") {
      span_requested = true;
    } else if (argument == "--monitor" && i + 1 < argc) {
      if (!parse_number(argv[++i], monitor_override) || monitor_override < 1 ||
          monitor_override > 64)
        return 2;
      --monitor_override;
    } else if (argument == "--profile" && i + 1 < argc) {
      profile_name = argv[++i];
      if (config::profile_settings_path(profile_name).empty())
        return 2;
    } else if (argument == "--screensaver-child") {
      screensaver_child = true;
    } else if (argument == "--wallpaper") {
      wallpaper = true;
    } else if (argument == "/s" || argument == "/S") {
      screensaver = true;
    } else if (argument == "/c" || argument == "/C" || argument.starts_with("/c:") ||
               argument.starts_with("/C:")) {
      capture_settings = true;
    } else if (argument == "/p" || argument == "/P" || argument.starts_with("/p:") ||
               argument.starts_with("/P:")) {
      const std::string_view parent = argument.size() > 3 ? argument.substr(3)
                                      : i + 1 < argc      ? std::string_view(argv[++i])
                                                          : std::string_view{};
      if (parent.empty()) {
        std::cerr << "Missing screensaver preview parent.\n";
        return 2;
      }
      const auto parsed =
          std::from_chars(parent.data(), parent.data() + parent.size(), preview_parent);
      if (parent.empty() || parsed.ec != std::errc{} ||
          parsed.ptr != parent.data() + parent.size() || preview_parent == 0) {
        std::cerr << "Invalid screensaver preview parent.\n";
        return 2;
      }
#ifndef _WIN32
      std::cerr << "Screensaver preview requires Windows.\n";
      return 2;
#endif
    } else if ((argument == "--config" || argument == "--preset" || argument == "--capture") &&
               i + 1 < argc) {
      const auto value = std::filesystem::path(argv[++i]);
      if (argument == "--config") {
        explicit_config = true;
        settings_path = value;
      } else if (argument == "--capture")
        capture_path = value;
      else
        preset =
            value.has_extension() ? value : resources::find("presets") / (value.string() + ".json");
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
                   "                 [--profile name] [--monitor N (1-based)]\n"
                   "                 [--span]\n"
                   "                 [--capture output.png] [--capture-at seconds] "
                   "[--capture-settings] [--wallpaper]\n";
      return 2;
    }
  }
  if ((!profile_name.empty() && explicit_config) ||
      (span_requested && (monitor_override >= 0 || preview_parent || screensaver_child)) ||
      (screensaver_child && (!screensaver || monitor_override < 0)) ||
      (wallpaper && monitor_override >= 0))
    return 2;
  if (!profile_name.empty())
    settings_path = config::profile_settings_path(profile_name);
  const bool saver_profiles = !explicit_config && profile_name.empty() && preset.empty();
  const auto saver_fallback_path = preset.empty() ? settings_path : preset;
  if (screensaver && !screensaver_child && saver_profiles && monitor_override < 0 &&
      !span_requested && !config::load(settings_path).settings.display.span_monitors) {
    const auto primary = config::profile_settings_path("monitor-1");
    if (std::filesystem::exists(primary))
      settings_path = primary;
  }
  if (wallpaper && (screensaver || preview_parent || capture_settings)) {
    std::cerr << "Wallpaper mode cannot be combined with screensaver or settings modes.\n";
    return 2;
  }
  if (capture_path.empty())
    if (const auto *legacy = std::getenv("BETTABYTE_CAPTURE"))
      capture_path = legacy;
  if (!capture_path.empty() && capture_path.extension() != ".png") {
    std::cerr << "Capture output must have a .png extension.\n";
    return 2;
  }
  const bool capturing = !capture_path.empty();
  auto source = preset.empty() ? settings_path : preset;
  if (preset.empty() && !profile_name.empty() && !std::filesystem::exists(settings_path))
    source = config::user_settings_path();
  const auto loaded = config::load(source, !preset.empty());
  auto settings = loaded.settings;
  if (monitor_override >= 0) {
    settings.display.monitor = monitor_override;
    settings.display.span_monitors = false;
  }
  if (span_requested)
    settings.display.span_monitors = true;
  if (!loaded.message.empty())
    std::cerr << "Configuration: " << loaded.message << '\n';
  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT |
                 (wallpaper ? FLAG_WINDOW_UNDECORATED : 0));
  InitWindow(1280, 720, "BettaByte");
  if (!IsWindowReady())
    return 1;
  if (!profile_name.empty())
    SetWindowTitle(("BettaByte / " + profile_name).c_str());
  int monitor_count = std::max(1, GetMonitorCount());
  auto desktop = [&] {
    std::vector<DesktopBounds> monitors;
    for (int i = 0; i < GetMonitorCount(); ++i) {
      const auto position = GetMonitorPosition(i);
      monitors.push_back({static_cast<int>(position.x), static_cast<int>(position.y),
                          GetMonitorWidth(i), GetMonitorHeight(i)});
    }
    return desktop_bounds(monitors);
  };
  auto resolved_monitor = [&](int requested) {
    return requested >= 0 && requested < monitor_count ? requested : 0;
  };
  auto place_on_monitor = [&](int requested) {
    const int target = resolved_monitor(requested);
    const auto origin = GetMonitorPosition(target);
    const int width = std::min(GetScreenWidth(), GetMonitorWidth(target));
    const int height = std::min(GetScreenHeight(), GetMonitorHeight(target));
    SetWindowSize(width, height);
    SetWindowPosition(static_cast<int>(origin.x) + (GetMonitorWidth(target) - width) / 2,
                      static_cast<int>(origin.y) + (GetMonitorHeight(target) - height) / 2);
  };
  int last_monitor = monitor_override >= 0 ? monitor_override : settings.display.monitor;
  if (!wallpaper && !preview_parent && last_monitor >= 0)
    place_on_monitor(last_monitor);
  ScreensaverGroup saver_group;
  const auto input_stamp = last_desktop_input();
  const auto icon_path = resources::find("Bettabyte.png");
  if (std::filesystem::exists(icon_path)) {
    auto icon = LoadImage(icon_path.string().c_str());
    if (IsImageValid(icon)) {
      ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
      SetWindowIcon(icon);
      UnloadImage(icon);
    }
  }
  if (!wallpaper && !screensaver && !preview_parent)
    SetWindowMinSize(800, 720);
  bool spanning = false;
  DesktopBounds previous_window{}, spanning_bounds{};
  auto apply_span = [&] {
    if (wallpaper || preview_parent)
      return;
    const bool desired = settings.display.span_monitors;
    const auto bounds = desktop();
    if (desired && (!spanning || bounds != spanning_bounds)) {
      if (!spanning) {
        const auto position = GetWindowPosition();
        previous_window = {static_cast<int>(position.x), static_cast<int>(position.y),
                           GetScreenWidth(), GetScreenHeight()};
      }
      SetWindowMinSize(1, 1);
      SetWindowState(FLAG_WINDOW_UNDECORATED);
      ClearWindowState(FLAG_WINDOW_RESIZABLE);
      SetWindowSize(bounds.width, bounds.height);
      SetWindowPosition(bounds.x, bounds.y);
      spanning_bounds = bounds;
      spanning = true;
    } else if (!desired && spanning) {
      ClearWindowState(FLAG_WINDOW_UNDECORATED);
      SetWindowState(FLAG_WINDOW_RESIZABLE);
      SetWindowSize(previous_window.width, previous_window.height);
      SetWindowPosition(previous_window.x, previous_window.y);
      SetWindowMinSize(800, 720);
      spanning = false;
    }
  };
  apply_span();
  if (screensaver && !spanning) {
    const int target = monitor_override >= 0 ? resolved_monitor(monitor_override) : 0;
    place_on_monitor(target);
    ToggleBorderlessWindowed();
    HideCursor();
    if (!screensaver_child && monitor_override < 0 &&
        !saver_group.start(saver_fallback_path, monitor_count, target, seed, saver_profiles)) {
      CloseWindow();
      return 1;
    }
  }
  if (screensaver && spanning)
    HideCursor();
  if (preview_parent) {
    if (!attach_preview(GetWindowHandle(), preview_parent)) {
      CloseWindow();
      return 2;
    }
  }
  SetExitKey(KEY_NULL);
  auto frame_limit = [&] {
    return wallpaper ? std::min(settings.display.fps, 30) : settings.display.fps;
  };
  SetTargetFPS(capturing ? 0 : frame_limit());
  // Closing a diagnostic window before it exports a frame is a failed capture.
  int exit_code = capturing ? 1 : 0;
  {
    rendering::AsciiRenderer ascii(960, 540, 256, 120);
    simulation::FishSimulation simulation(seed);
    ui::SettingsPanel panel;
    panel.message = loaded.message;
    if (!wallpaper && (capture_settings || std::getenv("BETTABYTE_SETTINGS_PREVIEW")))
      panel.toggle(settings);
    Camera3D camera{{0, 0, 10}, {0, 0, 0}, {0, 1, 0}, 40, CAMERA_PERSPECTIVE};
    double accumulator = 0;
    constexpr double step = 1.0 / 60.0;
    int frame = 0, last_fps = frame_limit();
    bool primed = false;
    std::string capture_notice;
    float notice_time = 0;
    while (!WindowShouldClose()) {
      const int connected = std::max(1, GetMonitorCount());
      if (connected != monitor_count) {
        monitor_count = connected;
        if (screensaver)
          break; // Close companion windows when the desktop topology changes.
        if (!wallpaper && !preview_parent && !spanning && last_monitor >= 0)
          place_on_monitor(last_monitor);
      }
      if (wallpaper && !capturing && IsWindowMinimized()) {
        accumulator = 0;
        WaitTime(0.1);
        PollInputEvents();
        continue;
      }
      if (screensaver && simulation.fish().animation_time > 0.5F &&
          (last_desktop_input() != input_stamp || GetKeyPressed() != 0 ||
           IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) ||
           std::abs(GetMouseDelta().x) > 2 || std::abs(GetMouseDelta().y) > 2))
        break;
      if (preview_parent && !preview_alive(preview_parent))
        break;
      if (!wallpaper && !screensaver && !preview_parent &&
          last_monitor != settings.display.monitor) {
        last_monitor = settings.display.monitor;
        if (last_monitor >= 0 && !spanning)
          place_on_monitor(last_monitor);
      }
      apply_span();
      if (!wallpaper && !screensaver && !preview_parent && IsKeyPressed(KEY_ESCAPE))
        panel.toggle(settings);
      if (!wallpaper && !screensaver && !preview_parent && !panel.visible && IsKeyPressed(KEY_F11))
        settings.display.span_monitors = !settings.display.span_monitors;
      if (!capturing && last_fps != frame_limit()) {
        last_fps = frame_limit();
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
      if (!wallpaper && !screensaver && !preview_parent)
        DrawText(panel.editing_color() ? "Color preview | ESC cancel"
                                       : "ESC settings | F11 span/window | F12 screenshot",
                 18, height - 24, 12, {82, 136, 132, 255});
      panel.draw(settings, settings_path);
      if (notice_time > 0) {
        DrawText(capture_notice.c_str(), 18, height - 45, 12, {154, 231, 207, 255});
        notice_time -= GetFrameTime();
      }
      EndDrawing();
      if (panel.open_monitors) {
        panel.open_monitors = false;
        std::string error;
        if (!config::save(settings_path, settings, error))
          panel.message = error;
        else if (open_monitor_aquariums(monitor_count))
          break;
        else
          panel.message = "Could not open all monitors. Check the windows already started.";
      }
      if (!wallpaper && !capturing && IsKeyPressed(KEY_F12)) {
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
