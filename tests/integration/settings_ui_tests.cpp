#include "ui/clock.h"
#include "ui/settings_panel.h"
#include <chrono>
#include <fstream>
#include <iostream>
#include <raylib.h>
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
      ("bettabyte-ui-test-" +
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
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(1280, 720, "BettaByte settings interaction test");
  if (!IsWindowReady())
    return 77;
  SetTargetFPS(120);
  const auto path = directory / "settings.json";
  try {
    cfg::Settings settings;
    const auto original = settings;
    bettabyte::ui::SettingsPanel panel;
    auto draw = [&] {
      BeginDrawing();
      ClearBackground(BLACK);
      panel.draw(settings, path);
      EndDrawing();
    };
    auto click = [&](int x, int y) {
      // Event IDs from raylib 5.5 AutomationEventType: position=7, down=6, up=5.
      PlayAutomationEvent({0, 7, {x, y, 0, 0}});
      PlayAutomationEvent({0, 6, {0, 0, 0, 0}});
      draw();
      PlayAutomationEvent({0, 5, {0, 0, 0, 0}});
      draw();
    };
    panel.toggle(settings);
    click(1100, 136);
    check(settings.fish.size != original.fish.size, "Slider did not update preview");
    check(!std::filesystem::exists(path), "Preview wrote settings");
    click(900, 650);
    check(settings == original && !panel.visible, "Cancel did not restore preview");

    panel.toggle(settings);
    click(1100, 136);
    const auto changed = settings;
    click(790, 650);
    check(!panel.visible && cfg::load(path, true).settings == changed,
          "Save did not persist settings");

    panel.toggle(settings);
    click(1020, 650);
    check(settings == original, "Restore did not preview defaults");
    panel.toggle(settings);
    check(settings == changed, "Escape cancellation lost saved values");

    panel.toggle(settings);
    {
      std::ofstream stream(directory / "exchange.json");
      stream << "{broken}";
    }
    click(790, 615);
    check(settings == changed && panel.visible, "Invalid import changed current settings");
    click(900, 615);
    check(cfg::load(directory / "exchange.json", true).settings == changed, "Export failed");
    click(1080, 95); // Clock tab.
    click(800, 325); // Style selector.
    check(settings.clock.style == 1, "Clock style selector failed");
    for (int i = 1; i <= cfg::clock_style_count; ++i) {
      click(800, 325);
      check(settings.clock.style == (i + 1) % cfg::clock_style_count,
            "Clock selector missed a style");
    }
    click(800, 425);
    check(settings.clock.date, "Date preview did not enable");
    click(800, 135); // Visibility toggle.
    check(!settings.clock.enabled, "Clock toggle failed");
    panel.toggle(settings);
    check(settings.clock.enabled, "Clock preview was not cancelled");
    check(settings.clock.style == 0, "Clock style was not cancelled");
    check(!settings.clock.date, "Date preview did not cancel");
    panel.toggle(settings);
    click(800, 325);
    click(800, 425);
    click(790, 650);
    check(cfg::load(path, true).settings.clock.style == 1, "Clock style did not persist");
    check(cfg::load(path, true).settings.clock.date, "Date did not persist");

    panel.toggle(settings);
    click(790, 95);   // Fish tab.
    click(1120, 190); // Body color swatch.
    check(panel.editing_color(), "Inspection camera should activate during color selection");
    const auto before_color = settings.fish.body;
    const auto original_fins = settings.fish.fins;
    click(1088, 287); // Green hue; picker stays inside the settings panel.
    click(1048, 230); // Saturated, bright area of the square.
    check(settings.fish.body.g > 180 && settings.fish.body.g > settings.fish.body.r &&
              settings.fish.body.g > settings.fish.body.b,
          "HSV square did not select green");
    check(settings.fish.fins == original_fins, "Body picker changed fin color");
    click(1008, 485); // Cancel the color dialog.
    check(!panel.editing_color(), "Inspection camera should deactivate when picker closes");
    check(settings.fish.body == before_color && panel.visible,
          "Picker cancel did not restore color");
    click(1120, 190);
    PlayAutomationEvent({0, 7, {978, 250, 0, 0}});
    PlayAutomationEvent({0, 6, {0, 0, 0, 0}});
    draw();
    PlayAutomationEvent({0, 7, {978, 470, 0, 0}});
    draw(); // Drag past bottom: clamp to black.
    PlayAutomationEvent({0, 5, {0, 0, 0, 0}});
    draw();
    check(settings.fish.body == cfg::Rgb{0, 0, 0}, "Square drag did not clamp to black");
    click(1088, 287); // Choose hue even while the value is zero.
    click(1048, 230);
    check(settings.fish.body.g > settings.fish.body.r &&
              settings.fish.body.g > settings.fish.body.b,
          "Picker lost hue after black");
    click(878, 485); // Done: retain the preview.
    check(panel.visible && cfg::load(path, true).settings.fish.body == before_color,
          "Picker wrote settings before Save");
    click(790, 650);
    check(cfg::load(path, true).settings.fish.body == settings.fish.body,
          "Picked color did not persist");
    panel.toggle(settings);
    click(1120, 190);
    click(1088, 350);
    panel.toggle(settings); // Esc closes picker before the settings panel.
    check(panel.visible && cfg::load(path, true).settings.fish.body == settings.fish.body,
          "Esc did not cancel the color preview");
    click(1120, 190);
    const auto picker_gallery = LoadRenderTexture(1280, 720);
    BeginDrawing();
    BeginTextureMode(picker_gallery);
    ClearBackground({180, 80, 140, 255}); // Known underlay to verify alpha compositing.
    panel.draw(settings, path);
    EndTextureMode();
    EndDrawing();
    auto picker_image = LoadImageFromTexture(picker_gallery.texture);
    ImageFlipVertical(&picker_image);
    const auto through_menu = GetImageColor(picker_image, 750, 500);
    check(through_menu.r > 60 && through_menu.b > 55, "Menu hides the underlying scene");
    check(ExportImage(picker_image, "color-picker-preview.png"), "Picker capture failed");
    UnloadImage(picker_image);
    UnloadRenderTexture(picker_gallery);
    panel.toggle(settings);
    panel.toggle(settings);

    const auto before_appearance = settings;
    panel.toggle(settings);
    for (int i = 0; i < 8; ++i) {
      click(1230, 265);
      check(static_cast<int>(settings.fish.variety) == (i + 1) % 8,
            "Variety selector did not cycle");
    }
    click(1230, 265); // Crowntail.
    click(1230, 333); // Apply first common color, without changing anatomy.
    check(settings.fish.variety == bettabyte::fish::Variety::Crowntail &&
              settings.fish.color_pattern == bettabyte::fish::Pattern::Solid,
          "Palette selector changed anatomy");
    click(800, 430); // Optional elephant ears.
    check(settings.fish.elephant_ears, "Elephant-ear modifier failed");
    check(settings.clock == before_appearance.clock, "Fish palette changed the clock");
    click(790, 650);
    check(cfg::load(path, true).settings == settings, "Variety and palette were not saved");
    panel.toggle(settings);
    click(1230, 265);
    panel.toggle(settings);
    check(cfg::load(path, true).settings == settings, "Appearance cancel did not restore settings");
    panel.toggle(settings);
    click(1190, 95); // Display tab.
    check(settings.display.monitor == -1, "Unexpected initial monitor selection");
    click(800, 136); // Select first monitor.
    check(settings.display.monitor == 0, "Monitor selector failed");
    for (int i = 0; i < GetMonitorCount(); ++i)
      click(800, 136);
    check(settings.display.monitor == -1, "Monitor selector did not wrap to automatic");
#ifdef _WIN32
    click(800, 216);
#else
    click(800, 189);
#endif
    check(settings.display.span_monitors, "Extended aquarium toggle failed");
    click(800, 136);
    check(!settings.display.span_monitors, "Selecting one monitor did not leave extended mode");
    for (int i = 0; i < GetMonitorCount(); ++i)
      click(800, 136);
    const auto monitor_preview = LoadRenderTexture(1280, 720);
    BeginDrawing();
    BeginTextureMode(monitor_preview);
    ClearBackground({5, 10, 19, 255});
    panel.draw(settings, path);
    EndTextureMode();
    EndDrawing();
    auto monitor_image = LoadImageFromTexture(monitor_preview.texture);
    ImageFlipVertical(&monitor_image);
    check(ExportImage(monitor_image, "monitor-settings-preview.png"),
          "Monitor panel capture failed");
    UnloadImage(monitor_image);
    UnloadRenderTexture(monitor_preview);
    const float previous_opacity = settings.display.menu_opacity;
#ifdef _WIN32
    click(960, 290); // Opacity slider below monitor controls.
#else
    click(960, 263);
#endif
    check(settings.display.menu_opacity < previous_opacity, "Menu opacity slider failed");
    panel.toggle(settings);
    check(settings.display.menu_opacity == previous_opacity, "Opacity preview did not cancel");

    const auto before_plants = settings;
    panel.toggle(settings);
    click(1170, 40); // Plant editor shortcut.
    click(800, 225); // Add.
    check(settings.plants.items.size() == 1, "Plant editor did not add an instance");
    for (int i = 0; i < 8; ++i) {
      click(1230, 257);
      check(static_cast<int>(settings.plants.items[0].species) == (i + 1) % 8,
            "Plant selector missed a species");
    }
    click(1110, 287); // Horizontal placement.
    check(settings.plants.items[0].x > 0.6F, "Plant placement slider failed");
    click(890, 95);  // Swim.
    click(800, 312); // Mystery mode.
    check(settings.fish.mystery_mode, "Mystery toggle failed");
    panel.toggle(settings);
    check(settings == before_plants, "Plant and Mystery previews did not cancel");
    panel.toggle(settings);
    click(1170, 40);
    click(800, 225);
    click(890, 95);
    click(800, 312);
    click(790, 650);
    check(cfg::load(path, true).settings.plants.items.size() == 1, "Plant placement did not save");
    check(cfg::load(path, true).settings.fish.mystery_mode, "Mystery mode did not save");
    panel.toggle(settings);
    click(1170, 40);
    click(1050, 225); // Delete selected plant.
    check(settings.plants.items.empty(), "Plant deletion failed");
    panel.toggle(settings);
    check(settings.plants.items.size() == 1, "Plant deletion did not cancel");

    std::tm time{};
    auto clock = cfg::Settings{}.clock;
    check(std::string(bettabyte::ui::clock_text(clock, time).data()) == "12:00:00 AM",
          "Midnight formatting failed");
    time.tm_hour = 12;
    check(std::string(bettabyte::ui::clock_text(clock, time).data()) == "12:00:00 PM",
          "Noon formatting failed");
    clock.format24 = true;
    clock.seconds = false;
    check(std::string(bettabyte::ui::clock_text(clock, time).data()) == "12:00",
          "24-hour formatting failed");
    time.tm_hour = 22;
    time.tm_min = 8;
    time.tm_sec = 35;
    time.tm_year = 126;
    time.tm_mon = 11;
    time.tm_mday = 10;
    time.tm_wday = 4;
    check(std::string(bettabyte::ui::clock_date(time).data()) == "Thursday 10 December 2026",
          "Clock date formatting failed");
    clock = cfg::Settings{}.clock;
    const auto gallery = LoadRenderTexture(1280, 1080);
    BeginDrawing();
    BeginTextureMode(gallery);
    ClearBackground({5, 10, 19, 255});
    for (int style = 0; style < cfg::clock_style_count; ++style) {
      clock.style = style;
      for (bool seconds : {false, true})
        for (bool date : {false, true})
          for (float scale : {0.6F, 1.6F})
            for (int position = 0; position < 4; ++position) {
              clock.seconds = seconds;
              clock.date = date;
              clock.scale = scale;
              clock.position = position;
              const auto b = bettabyte::ui::clock_bounds(clock, 800, 720);
              check(b.x >= 0 && b.y >= 0 && b.x + b.width <= 800 && b.y + b.height <= 720,
                    "Clock outside viewport");
            }
      clock.seconds = true;
      clock.date = true;
      clock.scale = 1;
      clock.position = 0;
      const auto b = bettabyte::ui::clock_bounds(clock, 1280, 720);
      const float x = static_cast<float>((style % 2) * 620 + 40),
                  y = static_cast<float>((style / 2) * 350 + 25);
      DrawText(bettabyte::ui::clock_style_names[static_cast<std::size_t>(style)],
               static_cast<int>(x), static_cast<int>(y), 16, {174, 205, 221, 255});
      Camera2D camera{};
      camera.target = {b.x, b.y};
      camera.offset = {x, y + 35};
      camera.zoom = 1;
      BeginMode2D(camera);
      bettabyte::ui::draw_clock_at(clock, time);
      EndMode2D();
    }
    EndTextureMode();
    EndDrawing();
    // Hidden windows have no reliable front buffer; capture the test render target.
    auto gallery_image = LoadImageFromTexture(gallery.texture);
    ImageFlipVertical(&gallery_image);
    check(ExportImage(gallery_image, "clock-styles-preview.png"), "Clock gallery export failed");
    UnloadImage(gallery_image);
    UnloadRenderTexture(gallery);
    std::cout
        << "Settings preview, cancel, save, restore, import, export, and clock toggle passed.\n";
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    CloseWindow();
    return 1;
  }
  CloseWindow();
}
