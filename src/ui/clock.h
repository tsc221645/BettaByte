#pragma once
#include "config/settings.h"
#include <array>
#include <ctime>
#include <raylib.h>
namespace bettabyte::ui {
inline constexpr std::array<const char *, config::clock_style_count> clock_style_names{
    "Digital ASCII", "Compact", "Seven segment", "Analog ASCII", "Terminal relief", "Pixel ASCII"};
Rectangle clock_bounds(const config::Settings::Clock &settings, int width, int height);
void draw_clock(const config::Settings::Clock &settings);
// Explicit time supports deterministic clock screenshots and boundary tests.
void draw_clock_at(const config::Settings::Clock &settings, const std::tm &time);
std::array<char, 16> clock_text(const config::Settings::Clock &settings, const std::tm &time);
std::array<char, 48> clock_date(const std::tm &time);
} // namespace bettabyte::ui
