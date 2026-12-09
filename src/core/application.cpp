#include "core/application.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <ctime>
#include <raylib.h>
#include <string_view>

#include "rendering/ascii_renderer.h"
#include "rendering/betta.h"
#include "simulation/fish_simulation.h"

namespace {
void draw_clock() {
  // Sample local wall time independently of simulation time and pauses.
  const std::time_t now = std::time(nullptr);
  std::tm local{};
#ifdef _WIN32
  if (localtime_s(&local, &now) != 0)
    return;
#else
  if (localtime_r(&now, &local) == nullptr)
    return;
#endif
  char time_text[6]{};
  char seconds[3]{};
  if (std::strftime(time_text, sizeof(time_text), "%I:%M", &local) == 0)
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
  const int spacing = std::clamp(GetScreenWidth() / 140, 4, 10);
  const int left = (GetScreenWidth() - 39 * spacing) / 2;
  const int top = std::max(24, GetScreenHeight() / 18);
  const Color mint{151, 244, 206, 255};
  const Color muted{57, 115, 107, 255};
  DrawText("[ LOCAL TIME ]", left, top - 18, 10, muted);
  for (int character = 0; character < 5; ++character) {
    for (int row = 0; row < 7; ++row)
      for (int column = 0; column < 5; ++column) {
        const bool lit = time_text[character] == ':'
                             ? column == 2 && (row == 2 || row == 4)
                             : digits[static_cast<std::size_t>(time_text[character] - '0')]
                                     [static_cast<std::size_t>(row * 5 + column)] == '1';
        if (lit)
          DrawText("#", left + (character * 6 + column) * spacing, top + row * spacing, spacing,
                   mint);
      }
  }
  const int side = left + 31 * spacing;
  DrawText(seconds, side, top + spacing, std::max(16, spacing * 3), {103, 189, 224, 255});
  DrawText(local.tm_hour < 12 ? "AM" : "PM", side, top + 5 * spacing, std::max(10, spacing * 2),
           mint);
  // Sixty ASCII ticks make the seconds visible without a solid progress bar.
  for (int tick = 0; tick < 60; ++tick) {
    const int x = left + (tick * 39 * spacing) / 60;
    DrawText(tick <= local.tm_sec ? "-" : ".", x, top + 8 * spacing, spacing,
             tick <= local.tm_sec ? mint : muted);
  }
}
} // namespace

namespace bettabyte {
int Application::run() const {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
  InitWindow(1280, 720, "BettaByte");
  if (!IsWindowReady())
    return 1;
  SetTargetFPS(60);
  {
    rendering::AsciiRenderer ascii(960, 540, 256, 120);
    simulation::FishSimulation simulation(1337U);
    Camera3D camera{
        {0.0F, 1.0F, 7.4F}, {0.0F, 0.8F, 0.0F}, {0.0F, 1.0F, 0.0F}, 40.0F, CAMERA_PERSPECTIVE};
    double accumulator = 0;
    constexpr double step = 1.0 / 60.0;
    int frame = 0;
    const char *capture = std::getenv("BETTABYTE_CAPTURE");
    while (!WindowShouldClose()) {
      accumulator += std::min(static_cast<double>(GetFrameTime()), 0.25);
      while (accumulator >= step) {
        simulation.update(static_cast<float>(step));
        accumulator -= step;
      }
      ascii.begin_scene();
      ClearBackground(BLACK);
      BeginMode3D(camera);
      rendering::draw_betta(simulation.fish());
      EndMode3D();
      ascii.end_scene();
      BeginDrawing();
      ClearBackground(BLACK);
      ascii.draw();
      draw_clock();
      EndDrawing();
      if (capture != nullptr && ++frame == 30) {
        TakeScreenshot(capture);
        break;
      }
    }
  }
  CloseWindow();
  return 0;
}
} // namespace bettabyte
