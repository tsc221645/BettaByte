#include "core/application.h"

#include <raylib.h>

namespace bettabyte {

int Application::run() const {
  InitWindow(960, 540, "BettaByte - Phase 0");
  SetTargetFPS(30);

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(Color{12, 18, 28, 255});
    DrawText("BettaByte", 40, 40, 42, Color{100, 210, 220, 255});
    DrawText("Native real-time ASCII aquarium - Phase 0 foundation", 44, 96, 20,
             Color{180, 195, 210, 255});
    DrawText("Rendering and simulation arrive in later phases.", 44, 128, 18,
             Color{130, 145, 165, 255});
    EndDrawing();
  }

  CloseWindow();
  return 0;
}

}  // namespace bettabyte
