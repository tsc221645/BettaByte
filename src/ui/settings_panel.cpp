#include "ui/settings_panel.h"
#include "core/resources.h"
#include "fish/color_presets.h"
#include "ui/clock.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <raylib.h>

namespace bettabyte::ui {
namespace {
constexpr Color panel{13, 22, 32, 255}, accent{112, 227, 198, 255}, text{206, 218, 229, 255};
bool draw_button(Rectangle bounds, const char *label, bool enabled, float opacity) {
  const bool hover = enabled && CheckCollisionPointRec(GetMousePosition(), bounds);
  DrawRectangleRec(bounds, Fade(hover ? Color{40, 77, 84, 255} : Color{26, 43, 55, 255}, opacity));
  DrawRectangleLinesEx(bounds, 1, hover ? accent : Color{47, 75, 88, 255});
  DrawText(label, static_cast<int>(bounds.x) + 7, static_cast<int>(bounds.y) + 7, 14, text);
  return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
config::Rgb &color_field(config::Settings &settings, int index) {
  switch (index) {
  case 1:
    return settings.fish.fins;
  case 2:
    return settings.ascii.tint;
  case 3:
    return settings.clock.primary;
  case 4:
    return settings.clock.secondary;
  case 5:
    return settings.display.background;
  case 6:
    return settings.fish.accent;
  default:
    return settings.fish.body;
  }
}
} // namespace
void SettingsPanel::toggle(config::Settings &settings) {
  if (picker_.visible) {
    picker_.cancel(color_field(settings, color_target_));
    return;
  }
  if (visible) {
    settings = snapshot_;
    visible = false;
  } else {
    snapshot_ = settings;
    visible = true;
  }
  editing_path_ = false;
  active_slider_ = -1;
}

void SettingsPanel::draw(config::Settings &s, const std::filesystem::path &save_path) {
  if (!visible)
    return;
  const bool blocked = picker_.visible;
  const float control_opacity = std::clamp(s.display.menu_opacity + 0.1F, 0.3F, 0.95F);
  auto button = [&](Rectangle bounds, const char *label) {
    return draw_button(bounds, label, !blocked, control_opacity);
  };
  const float x = static_cast<float>(GetScreenWidth()) - 552.0F, y = 16.0F;
  const float height = static_cast<float>(GetScreenHeight()) - 32.0F;
  DrawRectangleRec({x, y, 536, height}, Fade(panel, s.display.menu_opacity));
  DrawText("BETTABYTE / SETTINGS", static_cast<int>(x) + 18, 32, 20, accent);
  DrawText("Live preview | Esc cancels", static_cast<int>(x) + 18, 58, 12, text);
  if (button({x + 402, y + 12, 116, 27}, "Plants")) {
    tab_ = 5;
    active_slider_ = -1;
  }
  if (tab_ == 5)
    DrawRectangle(static_cast<int>(x) + 402, static_cast<int>(y) + 38, 116, 2, accent);
  const char *tabs[]{"Fish", "Swim", "ASCII", "Clock", "Display"};
  for (int i = 0; i < 5; ++i) {
    const Rectangle rect{x + 18 + static_cast<float>(i) * 100, y + 64, 94, 30};
    if (button(rect, tabs[i])) {
      tab_ = i;
      active_slider_ = -1;
    }
    if (tab_ == i)
      DrawRectangle(static_cast<int>(rect.x), static_cast<int>(rect.y) + 29, 94, 2, accent);
  }
  float row = y + 110;
  int slider_id = 0;
  auto slider = [&](const char *label, float &value, float low, float high) {
    const int id = slider_id++;
    DrawText(label, static_cast<int>(x) + 18, static_cast<int>(row) + 2, 14, text);
    const Rectangle track{x + 220, row + 4, 218, 10}, hit{x + 214, row - 3, 230, 26};
    if (!blocked && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), hit))
      active_slider_ = id;
    if (!blocked && active_slider_ == id && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
      value = low +
              (high - low) * std::clamp((GetMousePosition().x - track.x) / track.width, 0.0F, 1.0F);
    DrawRectangleRec(track, Fade({37, 57, 69, 255}, control_opacity));
    DrawRectangleRec({track.x, track.y, track.width * (value - low) / (high - low), track.height},
                     accent);
    DrawText(TextFormat("%.2f", static_cast<double>(value)), static_cast<int>(x) + 454,
             static_cast<int>(row) + 2, 14, text);
    row += 25;
  };
  auto integer = [&](const char *label, int &value, int low, int high) {
    float v = static_cast<float>(value);
    slider(label, v, static_cast<float>(low), static_cast<float>(high));
    value = static_cast<int>(std::round(v));
  };
  auto toggle = [&](const char *label, bool &value) {
    if (button({x + 18, row, 490, 23}, TextFormat("[%s] %s", value ? "x" : " ", label)))
      value = !value;
    row += 27;
  };
  auto color = [&](const char *label, int target) {
    auto &c = color_field(s, target);
    if (button({x + 18, row, 490, 30},
               TextFormat("%s    #%02X%02X%02X    Change", label, c.r, c.g, c.b))) {
      color_target_ = target;
      active_slider_ = -1;
      editing_path_ = false;
      picker_.open(c, label, {x + 110, row});
    }
    DrawRectangle(static_cast<int>(x) + 462, static_cast<int>(row) + 5, 32, 20,
                  {static_cast<unsigned char>(c.r), static_cast<unsigned char>(c.g),
                   static_cast<unsigned char>(c.b), 255});
    row += 38;
  };
  switch (tab_) {
  case 0:
    slider("Size", s.fish.size, 0.35F, 1.1F);
    slider("Scale pattern", s.fish.pattern, 0, 1);
    color("Body", 0);
    color("Fins", 1);
    {
      auto variety = static_cast<int>(s.fish.variety);
      const int count = static_cast<int>(fish::variety_names.size());
      if (button({x + 18, row, 36, 28}, "<"))
        variety = (variety + count - 1) % count;
      if (button({x + 472, row, 36, 28}, ">"))
        variety = (variety + 1) % count;
      s.fish.variety = static_cast<fish::Variety>(variety);
      DrawText(TextFormat("Variety: %s", fish::variety_names[static_cast<std::size_t>(variety)]),
               static_cast<int>(x) + 66, static_cast<int>(row) + 7, 14, text);
      row += 34;
      auto pattern = static_cast<int>(s.fish.color_pattern);
      const int patterns = static_cast<int>(fish::pattern_names.size());
      if (button({x + 18, row, 36, 28}, "<"))
        pattern = (pattern + patterns - 1) % patterns;
      if (button({x + 472, row, 36, 28}, ">"))
        pattern = (pattern + 1) % patterns;
      s.fish.color_pattern = static_cast<fish::Pattern>(pattern);
      DrawText(TextFormat("Pattern: %s", fish::pattern_names[static_cast<std::size_t>(pattern)]),
               static_cast<int>(x) + 66, static_cast<int>(row) + 7, 14, text);
      row += 34;
      auto palette = fish::selected_color_preset(s.fish);
      const int palettes = static_cast<int>(fish::color_presets().size());
      if (button({x + 18, row, 36, 28}, "<")) {
        palette = palette < 0 ? palettes - 1 : (palette + palettes - 1) % palettes;
        fish::apply_color_preset(s.fish, static_cast<std::size_t>(palette));
      }
      if (button({x + 472, row, 36, 28}, ">")) {
        palette = (palette + 1) % palettes;
        fish::apply_color_preset(s.fish, static_cast<std::size_t>(palette));
      }
      DrawText(TextFormat("Palette: %s",
                          palette < 0
                              ? "Custom"
                              : fish::color_presets()[static_cast<std::size_t>(palette)].name),
               static_cast<int>(x) + 66, static_cast<int>(row) + 7, 14, text);
      row += 34;
    }
    color("Accent / edge", 6);
    slider("Metallic sheen", s.fish.metallic, 0, 1);
    {
      bool ears = s.fish.elephant_ears || s.fish.variety == fish::Variety::ElephantEar;
      const bool before = ears;
      toggle("Elephant Ear pectoral fins", ears);
      if (before != ears) {
        s.fish.elephant_ears = ears;
        if (!ears && s.fish.variety == fish::Variety::ElephantEar)
          s.fish.variety = fish::Variety::Halfmoon;
      }
    }
    break;
  case 1:
    slider("Speed", s.fish.speed, 0.3F, 2);
    slider("Activity", s.fish.activity, 0, 1);
    slider("Screen roaming", s.fish.roaming, 0, 1);
    slider("Animation", s.fish.animation, 0, 2);
    slider("Vertical movement", s.fish.vertical_activity, 0, 1);
    slider("Minimum rest (s)", s.fish.rest_min, 0.5F, 10);
    slider("Maximum rest (s)", s.fish.rest_max, 0.5F, 15);
    toggle("Mystery mode", s.fish.mystery_mode);
    break;
  case 2:
    integer("Character size", s.ascii.cell_size, 3, 12);
    slider("Brightness", s.ascii.brightness, 0.5F, 2.5F);
    slider("Contrast", s.ascii.contrast, 0.5F, 2);
    toggle("Monochrome", s.ascii.monochrome);
    color("Monochrome tint", 2);
    break;
  case 3:
    toggle("Show clock", s.clock.enabled);
    toggle("24-hour format", s.clock.format24);
    toggle("Show seconds", s.clock.seconds);
    toggle("Show AM/PM (12 h)", s.clock.am_pm);
    toggle("Reserve space for clock", s.clock.reserve_space);
    slider("Clock size", s.clock.scale, 0.6F, 1.6F);
    {
      const char *positions[]{"Top center", "Top left", "Top right", "Bottom center"};
      if (button({x + 18, row, 490, 23}, positions[s.clock.position])) {
        s.clock.position = (s.clock.position + 1) % 4;
      }
      row += 27;
    }
    {
      const auto label =
          std::string("Style: ") + clock_style_names[static_cast<std::size_t>(s.clock.style)];
      if (button({x + 18, row, 490, 23}, label.c_str()))
        s.clock.style = (s.clock.style + 1) % config::clock_style_count;
      row += 27;
    }
    color("Digits", 3);
    color("Seconds", 4);
    toggle("Show date", s.clock.date);
    break;
  case 4: {
    const int count = GetMonitorCount();
    const auto label = s.display.monitor < 0
                           ? std::string("Monitor: automatic")
                           : "Monitor: " + std::to_string(s.display.monitor + 1) +
                                 (s.display.monitor < count
                                      ? " / " + std::string(GetMonitorName(s.display.monitor))
                                      : " / unavailable (using primary)");
    if (button({x + 18, row, 490, 23}, label.c_str())) {
      s.display.monitor = s.display.monitor + 1 >= count ? -1 : s.display.monitor + 1;
      s.display.span_monitors = false;
    }
    row += 27;
    const auto profile =
        save_path.filename() == "settings.json" ? std::string("main") : save_path.stem().string();
    DrawText(("Settings profile: " + profile).c_str(), static_cast<int>(x) + 18,
             static_cast<int>(row), 12, text);
    row += 25;
  }
#ifdef _WIN32
    if (button({x + 18, row, 490, 23}, "Save & open one aquarium per monitor"))
      open_monitors = true;
    row += 27;
#endif
    toggle("One aquarium across all monitors", s.display.span_monitors);
    integer("Target FPS", s.display.fps, 15, 120);
    integer("Internal render height", s.display.internal_height, 180, 1080);
    slider("Menu opacity", s.display.menu_opacity, 0.2F, 0.9F);
    color("Background", 5);
    break;
  case 5: {
    toggle("Show plants", s.plants.enabled);
    slider("Leaf sway", s.plants.sway, 0, 1);
    const int count = static_cast<int>(s.plants.items.size());
    plant_index_ = std::clamp(plant_index_, 0, std::max(0, count - 1));
    if (button({x + 18, row, 36, 27}, "<") && count > 0)
      plant_index_ = (plant_index_ + count - 1) % count;
    DrawText(TextFormat("Plant %d / %d", count ? plant_index_ + 1 : 0, count),
             static_cast<int>(x) + 70, static_cast<int>(row) + 7, 14, text);
    if (button({x + 472, row, 36, 27}, ">") && count > 0)
      plant_index_ = (plant_index_ + 1) % count;
    row += 34;
    if (button({x + 18, row, 235, 27}, "Add plant")) {
      if (count < 24) {
        config::Settings::Plant p;
        p.x = 0.12F + 0.19F * static_cast<float>(count % 5);
        s.plants.items.push_back(p);
        plant_index_ = count;
      } else
        message = "Maximum of 24 plants.";
    }
    if (button({x + 265, row, 243, 27}, "Remove plant") && !s.plants.items.empty()) {
      s.plants.items.erase(s.plants.items.begin() + plant_index_);
      plant_index_ = std::max(0, plant_index_ - 1);
    }
    row += 34;
    if (!s.plants.items.empty()) {
      auto &p = s.plants.items[static_cast<std::size_t>(plant_index_)];
      int species = static_cast<int>(p.species);
      if (button({x + 18, row, 36, 27}, "<"))
        species = (species + 7) % 8;
      if (button({x + 472, row, 36, 27}, ">"))
        species = (species + 1) % 8;
      p.species = static_cast<plants::Species>(species);
      DrawText(plants::species_names[static_cast<std::size_t>(species)], static_cast<int>(x) + 70,
               static_cast<int>(row) + 7, 14, text);
      row += 34;
      slider("Horizontal position", p.x, 0, 1);
      slider("Vertical position", p.y, 0, 1);
      slider("Plant size", p.size, 0.2F, 2);
      slider("Depth", p.depth, 0, 1);
    } else {
      DrawText("Add a plant to place it in the aquarium.", static_cast<int>(x) + 18,
               static_cast<int>(row) + 8, 14, text);
    }
    break;
  }
  }
  if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
    active_slider_ = -1;
  config::validate(s);

  const float footer = static_cast<float>(GetScreenHeight()) - 166;
  DrawText("JSON file to import / export:", static_cast<int>(x) + 18, static_cast<int>(footer), 12,
           text);
  if (exchange_path_[0] == '\0') {
    const auto path = (save_path.parent_path() / "exchange.json").string();
    std::snprintf(exchange_path_.data(), exchange_path_.size(), "%s", path.c_str());
  }
  const Rectangle field{x + 18, footer + 17, 490, 25};
  if (!blocked && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    editing_path_ = CheckCollisionPointRec(GetMousePosition(), field);
  if (editing_path_) {
    int character = GetCharPressed();
    while (character > 0) {
      const auto length = std::strlen(exchange_path_.data());
      if (character >= 32 && character < 127 && length + 1 < exchange_path_.size()) {
        exchange_path_[length] = static_cast<char>(character);
        exchange_path_[length + 1] = '\0';
      }
      character = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) {
      const auto length = std::strlen(exchange_path_.data());
      if (length > 0)
        exchange_path_[length - 1] = '\0';
    }
    if (IsKeyPressed(KEY_ENTER))
      editing_path_ = false;
  }
  DrawRectangleRec(field, Fade({21, 35, 45, 255}, control_opacity));
  BeginScissorMode(static_cast<int>(field.x) + 4, static_cast<int>(field.y),
                   static_cast<int>(field.width) - 8, 25);
  DrawText(exchange_path_.data(), static_cast<int>(field.x) + 4, static_cast<int>(field.y) + 6, 12,
           editing_path_ ? accent : text);
  EndScissorMode();
  if (button({x + 18, footer + 48, 112, 28}, "Import")) {
    const auto result = config::load(exchange_path_.data(), true);
    if (result.valid) {
      s = result.settings;
      message = "Imported. Save to keep changes. " + result.message;
    } else
      message = "Could not import: " + result.message;
  }
  if (button({x + 138, footer + 48, 112, 28}, "Export")) {
    std::string error;
    message = config::save(exchange_path_.data(), s, error) ? "Exported." : error;
  }
  constexpr const char *presets[]{"midnight", "crimson", "ghost", "terminal", "natural", "galaxy"};
  if (button({x + 258, footer + 48, 250, 28}, TextFormat("Preset: %s", presets[preset_index_]))) {
    const auto result = config::load(
        resources::find("presets") / (std::string(presets[preset_index_]) + ".json"), true);
    if (result.valid) {
      s = result.settings;
      message = std::string("Previewing preset: ") + presets[preset_index_] + ".";
    } else
      message = "Preset error: " + result.message;
    preset_index_ = (preset_index_ + 1) % 6;
  }
  if (button({x + 18, footer + 83, 112, 28}, "Save")) {
    std::string error;
    if (config::save(save_path, s, error)) {
      snapshot_ = s;
      visible = false;
      message = "Settings saved.";
    } else
      message = error;
  }
  if (button({x + 138, footer + 83, 112, 28}, "Cancel")) {
    s = snapshot_;
    visible = false;
  }
  if (button({x + 258, footer + 83, 112, 28}, "Restore")) {
    s = config::Settings{};
    message = "Previewing defaults. Save to keep changes.";
  }
  BeginScissorMode(static_cast<int>(x) + 18, static_cast<int>(footer) + 119, 490, 30);
  DrawText(message.c_str(), static_cast<int>(x) + 18, static_cast<int>(footer) + 119, 12, accent);
  EndScissorMode();
  picker_.draw(color_field(s, color_target_),
               std::clamp(s.display.menu_opacity + 0.15F, 0.35F, 0.95F));
}
} // namespace bettabyte::ui
