#include "core/application.h"

#include <raylib.h>

#include "rendering/ascii_renderer.h"

namespace bettabyte {

int Application::run() const {
  InitWindow(1280, 720, "BettaByte - Phase 1 ASCII Renderer");
  SetTargetFPS(30);

  rendering::AsciiRenderer ascii_renderer(640, 360, 128, 72);
  Camera3D camera{};
  camera.position = Vector3{5.0F, 3.5F, 5.0F};
  camera.target = Vector3{0.0F, 0.5F, 0.0F};
  camera.up = Vector3{0.0F, 1.0F, 0.0F};
  camera.fovy = 45.0F;
  camera.projection = CAMERA_PERSPECTIVE;

  while (!WindowShouldClose()) {
    UpdateCamera(&camera, CAMERA_ORBITAL);
    ascii_renderer.begin_scene();
    ClearBackground(Color{5, 9, 16, 255});
    BeginMode3D(camera);
    DrawPlane(Vector3{0.0F, -0.65F, 0.0F}, Vector2{8.0F, 8.0F}, Color{12, 42, 48, 255});
    DrawCube(Vector3{0.0F, 0.45F, 0.0F}, 1.4F, 1.4F, 1.4F, Color{45, 170, 190, 255});
    DrawCubeWires(Vector3{0.0F, 0.45F, 0.0F}, 1.4F, 1.4F, 1.4F, Color{160, 245, 235, 255});
    DrawSphere(Vector3{2.0F, 0.15F, -0.7F}, 0.55F, Color{185, 80, 170, 255});
    DrawCylinder(Vector3{-1.8F, 0.2F, -0.8F}, 0.55F, 0.55F, 1.4F, 12,
                 Color{190, 145, 55, 255});
    DrawCircle3D(Vector3{0.0F, 0.02F, 0.0F}, 2.8F, Vector3{1.0F, 0.0F, 0.0F}, 90.0F,
                 Color{70, 200, 180, 180});
    DrawGrid(8, 1.0F);
    EndMode3D();
    ascii_renderer.end_scene();

    BeginDrawing();
    ascii_renderer.draw();
    DrawText("PHASE 1  |  GPU ASCII POST-PROCESS", 18, 14, 18, Color{160, 235, 225, 255});
    DrawText("Orbit camera: drag mouse / arrow keys", 18, 38, 14, Color{145, 165, 180, 255});
    EndDrawing();
  }

  CloseWindow();
  return 0;
}

}  // namespace bettabyte
