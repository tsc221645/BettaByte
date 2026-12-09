#include "ui/clock.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <ctime>
#include <string_view>

namespace bettabyte::ui {
namespace {
int spacing_for(const config::Settings::Clock &s, int width, int height) {
  int spacing = std::clamp(static_cast<int>(static_cast<float>(width) / 140.0F * s.scale), 4, 16);
  const int columns = s.style == 3 ? 25 : 39;
  const int rows = s.style == 3 ? 22 : 10;
  // Keep each style inside the window, including at large scale on narrow displays.
  spacing = std::min(spacing, std::max(2, (width - 36) / columns));
  spacing = std::min(spacing, std::max(2, (height - 54) / rows));
  return spacing;
}
Color color(config::Rgb c) {
  return {static_cast<unsigned char>(c.r), static_cast<unsigned char>(c.g),
          static_cast<unsigned char>(c.b), 255};
}

void analog(const config::Settings::Clock &s, const std::tm &time, Rectangle bounds, int spacing) {
  constexpr int columns = 25, rows = 21;
  std::array<char, columns * rows> cells{};
  std::array<Color, columns * rows> colors{};
  const Color primary = color(s.primary), secondary = color(s.secondary);
  auto put = [&](int x, int y, char glyph, Color ink) {
    if (x >= 0 && x < columns && y >= 0 && y < rows) {
      const auto i = static_cast<std::size_t>(y * columns + x);
      cells[i] = glyph;
      colors[i] = ink;
    }
  };
  auto hand = [&](float turns, float length, char glyph, Color ink) {
    const float angle = turns * 2 * PI - PI / 2;
    const int steps = static_cast<int>(length * 4);
    for (int i = 1; i <= steps; ++i) {
      const float r = length * static_cast<float>(i) / static_cast<float>(steps);
      put(12 + static_cast<int>(std::round(std::cos(angle) * r)),
          10 + static_cast<int>(std::round(std::sin(angle) * r)), glyph, ink);
    }
  };
  for (int tick = 0; tick < 60; ++tick) {
    const float angle = static_cast<float>(tick) * 2 * PI / 60 - PI / 2;
    put(12 + static_cast<int>(std::round(std::cos(angle) * 9)),
        10 + static_cast<int>(std::round(std::sin(angle) * 9)), tick % 5 == 0 ? 'o' : '.',
        Fade(primary, tick % 5 == 0 ? 1.0F : 0.4F));
  }
  if (s.seconds)
    hand(static_cast<float>(time.tm_sec) / 60, 8, '.', secondary);
  hand((static_cast<float>(time.tm_min) + static_cast<float>(time.tm_sec) / 60) / 60, 7, '+',
       primary);
  hand((static_cast<float>(time.tm_hour % 12) + static_cast<float>(time.tm_min) / 60) / 12, 4.5F,
       '#', primary);
  put(12, 10, '@', secondary);
  for (int y = 0; y < rows; ++y)
    for (int x = 0; x < columns; ++x) {
      const auto i = static_cast<std::size_t>(y * columns + x);
      if (cells[i]) {
        const char glyph[]{cells[i], '\0'};
        DrawText(glyph, static_cast<int>(bounds.x) + x * spacing,
                 static_cast<int>(bounds.y) + y * spacing, spacing, colors[i]);
      }
    }
  const int dial_font = std::max(10, spacing + 1);
  for (const auto &mark : std::array<std::pair<const char *, Vector2>, 4>{
           {{"12", {11, 3}}, {"3", {19, 10}}, {"6", {12, 17}}, {"9", {5, 10}}}}) {
    DrawText(mark.first, static_cast<int>(bounds.x) + static_cast<int>(mark.second.x) * spacing,
             static_cast<int>(bounds.y) + static_cast<int>(mark.second.y) * spacing, dial_font,
             Fade(primary, 0.6F));
  }
  const auto label = clock_text(s, time);
  const int font = std::max(10, spacing + 2);
  DrawText(label.data(),
           static_cast<int>(bounds.x) +
               (static_cast<int>(bounds.width) - MeasureText(label.data(), font)) / 2,
           static_cast<int>(bounds.y) + 21 * spacing, font, secondary);
}

void seven_segment(char digit, int left, int top, int spacing, Color ink) {
  constexpr std::array<unsigned int, 10> masks{0x3f, 0x06, 0x5b, 0x4f, 0x66,
                                               0x6d, 0x7d, 0x07, 0x7f, 0x6f};
  const auto mask = masks[static_cast<std::size_t>(digit - '0')];
  auto segment = [&](unsigned int bit, int x, int y, bool vertical) {
    const Color tint = (mask & (1U << bit)) ? ink : Fade(ink, 0.12F);
    const int length = vertical ? 2 : 3;
    for (int i = 0; i < length; ++i)
      DrawText(vertical ? "|" : "_", left + (x + (vertical ? 0 : i)) * spacing,
               top + (y + (vertical ? i : 0)) * spacing, spacing, tint);
  };
  segment(0, 1, 0, false);
  segment(1, 4, 1, true);
  segment(2, 4, 4, true);
  segment(3, 1, 6, false);
  segment(4, 0, 4, true);
  segment(5, 0, 1, true);
  segment(6, 1, 3, false);
}
} // namespace

std::array<char, 16> clock_text(const config::Settings::Clock &settings, const std::tm &time) {
  std::array<char, 16> result{};
  const char *format = settings.format24
                           ? (settings.seconds ? "%H:%M:%S" : "%H:%M")
                           : (settings.seconds ? (settings.am_pm ? "%I:%M:%S %p" : "%I:%M:%S")
                                               : (settings.am_pm ? "%I:%M %p" : "%I:%M"));
  std::strftime(result.data(), result.size(), format, &time);
  return result;
}

Rectangle clock_bounds(const config::Settings::Clock &s, int width, int height) {
  const int spacing = spacing_for(s, width, height);
  const float w = static_cast<float>((s.style == 3 ? 25 : s.style == 1 ? 31 : 39) * spacing);
  const float h = static_cast<float>((s.style == 3 ? 22 : s.style == 1 ? 5 : 10) * spacing + 18);
  float x = (static_cast<float>(width) - w) * 0.5F;
  if (s.position == 1)
    x = 18;
  if (s.position == 2)
    x = static_cast<float>(width) - w - 18;
  const float y = s.position == 3 ? static_cast<float>(height) - h - 18 : 18;
  return {std::max(4.0F, x), std::max(4.0F, y), w, h};
}
void draw_clock(const config::Settings::Clock &s) {
  if (!s.enabled)
    return;
  const std::time_t now = std::time(nullptr);
  std::tm local{};
#ifdef _WIN32
  if (localtime_s(&local, &now) != 0)
    return;
#else
  if (localtime_r(&now, &local) == nullptr)
    return;
#endif
  draw_clock_at(s, local);
}

void draw_clock_at(const config::Settings::Clock &s, const std::tm &local) {
  if (!s.enabled)
    return;
  const auto bounds = clock_bounds(s, GetScreenWidth(), GetScreenHeight());
  const int spacing = spacing_for(s, GetScreenWidth(), GetScreenHeight());
  if (s.style == 3) {
    analog(s, local, bounds, spacing);
    return;
  }
  if (s.style == 1) {
    const auto label = clock_text(s, local);
    const int font = spacing * 3;
    int left = static_cast<int>(bounds.x) +
               (static_cast<int>(bounds.width) - MeasureText(label.data(), font)) / 2;
    const int top = static_cast<int>(bounds.y) + spacing;
    std::array<char, 6> hours{};
    std::copy_n(label.data(), 5, hours.data());
    DrawText(hours.data(), left, top, font, color(s.primary));
    left += MeasureText(hours.data(), font) + font / 10;
    if (s.seconds) {
      std::array<char, 4> seconds{};
      std::copy_n(label.data() + 5, 3, seconds.data());
      DrawText(seconds.data(), left, top, font, color(s.secondary));
      left += MeasureText(seconds.data(), font) + font / 10;
    }
    DrawText(label.data() + (s.seconds ? 8 : 5), left, top, font, color(s.primary));
    DrawText("[ LOCAL ]", static_cast<int>(bounds.x), static_cast<int>(bounds.y) + 4 * spacing, 10,
             Fade(color(s.secondary), 0.6F));
    return;
  }
  char text[6]{}, seconds[3]{};
  if (std::strftime(text, sizeof(text), s.format24 ? "%H:%M" : "%I:%M", &local) == 0)
    return;
  if (std::strftime(seconds, sizeof(seconds), "%S", &local) == 0)
    return;
  constexpr std::array<std::string_view, 10> digits{"01110"
                                                    "11011"
                                                    "11011"
                                                    "11011"
                                                    "11011"
                                                    "11011"
                                                    "01110",
                                                    "00110"
                                                    "01110"
                                                    "00110"
                                                    "00110"
                                                    "00110"
                                                    "00110"
                                                    "11111",
                                                    "01110"
                                                    "11011"
                                                    "00011"
                                                    "00110"
                                                    "01100"
                                                    "11000"
                                                    "11111",
                                                    "11110"
                                                    "00011"
                                                    "00011"
                                                    "01110"
                                                    "00011"
                                                    "00011"
                                                    "11110",
                                                    "11011"
                                                    "11011"
                                                    "11011"
                                                    "11111"
                                                    "00011"
                                                    "00011"
                                                    "00011",
                                                    "11111"
                                                    "11000"
                                                    "11000"
                                                    "11110"
                                                    "00011"
                                                    "11011"
                                                    "01110",
                                                    "01110"
                                                    "11000"
                                                    "11000"
                                                    "11110"
                                                    "11011"
                                                    "11011"
                                                    "01110",
                                                    "11111"
                                                    "00011"
                                                    "00110"
                                                    "00110"
                                                    "01100"
                                                    "01100"
                                                    "01100",
                                                    "01110"
                                                    "11011"
                                                    "11011"
                                                    "01110"
                                                    "11011"
                                                    "11011"
                                                    "01110",
                                                    "01110"
                                                    "11011"
                                                    "11011"
                                                    "01111"
                                                    "00011"
                                                    "00011"
                                                    "01110"};
  const int left = static_cast<int>(bounds.x), top = static_cast<int>(bounds.y) + 18;
  auto color = [](config::Rgb c) {
    return Color{static_cast<unsigned char>(c.r), static_cast<unsigned char>(c.g),
                 static_cast<unsigned char>(c.b), 255};
  };
  const Color primary = color(s.primary), secondary = color(s.secondary);
  DrawText("[ LOCAL TIME ]", left, top - 16, 10, Fade(primary, 0.5F));
  for (int ch = 0; ch < 5; ++ch)
    for (int row = 0; row < 7; ++row)
      for (int col = 0; col < 5; ++col) {
        const bool lit = text[ch] == ':' ? col == 2 && (row == 2 || row == 4)
                                         : digits[static_cast<std::size_t>(text[ch] - '0')]
                                                 [static_cast<std::size_t>(row * 5 + col)] == '1';
        if (lit && (s.style != 2 || text[ch] == ':'))
          DrawText("#", left + (ch * 6 + col) * spacing, top + row * spacing, spacing, primary);
      }
  if (s.style == 2)
    for (int ch = 0; ch < 5; ++ch)
      if (text[ch] != ':')
        seven_segment(text[ch], left + ch * 6 * spacing, top, spacing, primary);
  const int side = left + 31 * spacing;
  if (s.seconds)
    DrawText(seconds, side, top + spacing, std::max(16, spacing * 3), secondary);
  if (s.am_pm && !s.format24)
    DrawText(local.tm_hour < 12 ? "AM" : "PM", side, top + 5 * spacing, std::max(10, spacing * 2),
             primary);
  if (s.seconds)
    for (int tick = 0; tick < 60; ++tick)
      DrawText(tick <= local.tm_sec ? "-" : ".", left + tick * 39 * spacing / 60, top + 8 * spacing,
               spacing, Fade(primary, tick <= local.tm_sec ? 1.0F : 0.25F));
}
} // namespace bettabyte::ui
