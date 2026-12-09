#include "ui/settings_panel.h"
#include "fish/color_presets.h"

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
  const std::array<config::Rgb *, 7> colors{&settings.fish.body,       &settings.fish.fins,
                                            &settings.ascii.tint,      &settings.clock.primary,
                                            &settings.clock.secondary, &settings.display.background,
                                            &settings.fish.accent};
  return *colors[static_cast<std::size_t>(index)];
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
  DrawText("BETTABYTE / AJUSTES", static_cast<int>(x) + 18, 32, 20, accent);
  DrawText("Vista previa en vivo | Esc cancela", static_cast<int>(x) + 18, 58, 12, text);
  const char *tabs[]{"Pez", "Nado", "ASCII", "Reloj", "Pantalla"};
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
               TextFormat("%s    #%02X%02X%02X    Cambiar", label, c.r, c.g, c.b))) {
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
    slider("Tamano", s.fish.size, 0.35F, 1.1F);
    slider("Patron de escamas", s.fish.pattern, 0, 1);
    color("Cuerpo", 0);
    color("Aletas", 1);
    {
      auto variety = static_cast<int>(s.fish.variety);
      const int count = static_cast<int>(fish::variety_names.size());
      if (button({x + 18, row, 36, 28}, "<"))
        variety = (variety + count - 1) % count;
      if (button({x + 472, row, 36, 28}, ">"))
        variety = (variety + 1) % count;
      s.fish.variety = static_cast<fish::Variety>(variety);
      DrawText(TextFormat("Variedad: %s", fish::variety_names[static_cast<std::size_t>(variety)]),
               static_cast<int>(x) + 66, static_cast<int>(row) + 7, 14, text);
      row += 34;
      auto pattern = static_cast<int>(s.fish.color_pattern);
      const int patterns = static_cast<int>(fish::pattern_names.size());
      if (button({x + 18, row, 36, 28}, "<"))
        pattern = (pattern + patterns - 1) % patterns;
      if (button({x + 472, row, 36, 28}, ">"))
        pattern = (pattern + 1) % patterns;
      s.fish.color_pattern = static_cast<fish::Pattern>(pattern);
      DrawText(TextFormat("Patron: %s", fish::pattern_names[static_cast<std::size_t>(pattern)]),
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
      DrawText(TextFormat("Paleta: %s",
                          palette < 0
                              ? "Personalizada"
                              : fish::color_presets()[static_cast<std::size_t>(palette)].name),
               static_cast<int>(x) + 66, static_cast<int>(row) + 7, 14, text);
      row += 34;
    }
    color("Acento / borde", 6);
    slider("Brillo metalico", s.fish.metallic, 0, 1);
    {
      bool ears = s.fish.elephant_ears || s.fish.variety == fish::Variety::ElephantEar;
      const bool before = ears;
      toggle("Aletas pectorales Elephant Ear", ears);
      if (before != ears) {
        s.fish.elephant_ears = ears;
        if (!ears && s.fish.variety == fish::Variety::ElephantEar)
          s.fish.variety = fish::Variety::Halfmoon;
      }
    }
    break;
  case 1:
    slider("Velocidad", s.fish.speed, 0.3F, 2);
    slider("Actividad", s.fish.activity, 0, 1);
    slider("Recorrido por pantalla", s.fish.roaming, 0, 1);
    slider("Animacion", s.fish.animation, 0, 2);
    slider("Movimiento vertical", s.fish.vertical_activity, 0, 1);
    slider("Pausa minima (s)", s.fish.rest_min, 0.5F, 10);
    slider("Pausa maxima (s)", s.fish.rest_max, 0.5F, 15);
    break;
  case 2:
    integer("Tamano caracteres", s.ascii.cell_size, 3, 12);
    slider("Brillo", s.ascii.brightness, 0.5F, 2.5F);
    slider("Contraste", s.ascii.contrast, 0.5F, 2);
    toggle("Monocromatico", s.ascii.monochrome);
    color("Color monocromo", 2);
    break;
  case 3:
    toggle("Mostrar reloj", s.clock.enabled);
    toggle("Formato 24 horas", s.clock.format24);
    toggle("Mostrar segundos", s.clock.seconds);
    toggle("Mostrar AM/PM (12 h)", s.clock.am_pm);
    toggle("Reservar espacio para reloj", s.clock.reserve_space);
    slider("Tamano reloj", s.clock.scale, 0.6F, 1.6F);
    {
      const char *positions[]{"Arriba centro", "Arriba izquierda", "Arriba derecha",
                              "Abajo centro"};
      if (button({x + 18, row, 490, 23}, positions[s.clock.position])) {
        s.clock.position = (s.clock.position + 1) % 4;
      }
      row += 27;
    }
    {
      const char *styles[]{"Estilo: Digital ASCII", "Estilo: Compacto", "Estilo: Siete segmentos",
                           "Estilo: Analogico ASCII"};
      if (button({x + 18, row, 490, 23}, styles[s.clock.style]))
        s.clock.style = (s.clock.style + 1) % 4;
      row += 27;
    }
    color("Digitos", 3);
    color("Segundos", 4);
    break;
  case 4:
    integer("FPS objetivo", s.display.fps, 15, 120);
    integer("Resolucion interna (alto)", s.display.internal_height, 180, 1080);
    slider("Opacidad del menu", s.display.menu_opacity, 0.2F, 0.9F);
    color("Fondo", 5);
    break;
  }
  if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
    active_slider_ = -1;
  config::validate(s);

  const float footer = static_cast<float>(GetScreenHeight()) - 166;
  DrawText("Archivo JSON para importar / exportar:", static_cast<int>(x) + 18,
           static_cast<int>(footer), 12, text);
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
  if (button({x + 18, footer + 48, 112, 28}, "Importar")) {
    const auto result = config::load(exchange_path_.data(), true);
    if (result.valid) {
      s = result.settings;
      message = "Importado. Guardar para conservar. " + result.message;
    } else
      message = "No se pudo importar: " + result.message;
  }
  if (button({x + 138, footer + 48, 112, 28}, "Exportar")) {
    std::string error;
    message = config::save(exchange_path_.data(), s, error) ? "Exportado." : error;
  }
  constexpr const char *presets[]{"midnight", "crimson", "ghost", "terminal", "natural", "galaxy"};
  if (button({x + 258, footer + 48, 250, 28}, TextFormat("Preset: %s", presets[preset_index_]))) {
    const auto result = config::load(
        std::filesystem::path("presets") / (std::string(presets[preset_index_]) + ".json"), true);
    if (result.valid) {
      s = result.settings;
      message = std::string("Preset ") + presets[preset_index_] + " en vista previa.";
    } else
      message = "Error de preset: " + result.message;
    preset_index_ = (preset_index_ + 1) % 6;
  }
  if (button({x + 18, footer + 83, 112, 28}, "Guardar")) {
    std::string error;
    if (config::save(save_path, s, error)) {
      snapshot_ = s;
      visible = false;
      message = "Ajustes guardados.";
    } else
      message = error;
  }
  if (button({x + 138, footer + 83, 112, 28}, "Cancelar")) {
    s = snapshot_;
    visible = false;
  }
  if (button({x + 258, footer + 83, 112, 28}, "Restaurar")) {
    s = config::Settings{};
    message = "Predeterminados en vista previa.";
  }
  BeginScissorMode(static_cast<int>(x) + 18, static_cast<int>(footer) + 119, 490, 30);
  DrawText(message.c_str(), static_cast<int>(x) + 18, static_cast<int>(footer) + 119, 12, accent);
  EndScissorMode();
  picker_.draw(color_field(s, color_target_),
               std::clamp(s.display.menu_opacity + 0.15F, 0.35F, 0.95F));
}
} // namespace bettabyte::ui
