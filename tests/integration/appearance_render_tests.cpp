#include "fish/color_presets.h"
#include "rendering/ascii_renderer.h"
#include "rendering/betta.h"
#include <iostream>
#include <raylib.h>
#include <stdexcept>

namespace {
void export_target(RenderTexture2D target, const char *path) {
  auto image = LoadImageFromTexture(target.texture);
  ImageFlipVertical(&image);
  auto pixels = LoadImageColors(image);
  int visible = 0;
  for (int i = 0; i < image.width * image.height; ++i)
    if (pixels[i].r > 15 || pixels[i].g > 15 || pixels[i].b > 15)
      ++visible;
  UnloadImageColors(pixels);
  const bool saved = ExportImage(image, path);
  UnloadImage(image);
  if (!saved || visible < 10000)
    throw std::runtime_error("Appearance gallery is empty or could not be exported");
}
} // namespace
int main() {
  using namespace bettabyte;
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(1280, 720, "BettaByte appearance render test");
  if (!IsWindowReady())
    return 77;
  int status = 0;
  {
    rendering::AsciiRenderer ascii(960, 540, 256, 120);
    config::Settings settings;
    settings.ascii.cell_size = 4;
    ascii.configure(settings, 1280, 720);
    simulation::Fish specimen;
    specimen.position = {0, 0, 0};
    specimen.forward = {1, 0, 0};
    specimen.size = 0.95F;
    specimen.animation_time = 1.2F;
    specimen.swim_phase = 0.7F;
    const Camera3D camera{{-0.5F, 0, 7.3F}, {-0.5F, 0, 0}, {0, 1, 0}, 40, CAMERA_PERSPECTIVE};
    auto draw_specimen = [&] {
      ascii.begin_scene();
      ClearBackground(BLACK);
      BeginMode3D(camera);
      rendering::draw_betta(specimen, settings.fish);
      EndMode3D();
      ascii.end_scene();
    };
    auto gallery = LoadRenderTexture(1280, 1440);
    try {
      BeginTextureMode(gallery);
      ClearBackground(BLACK);
      EndTextureMode();
      for (std::size_t i = 0; i < fish::variety_ids.size(); ++i) {
        settings.fish.variety = static_cast<fish::Variety>(i);
        draw_specimen();
        BeginTextureMode(gallery);
        Camera2D tile{};
        tile.offset = {static_cast<float>((i % 2) * 640), static_cast<float>((i / 2) * 360)};
        tile.zoom = 0.5F;
        BeginMode2D(tile);
        ascii.draw();
        EndMode2D();
        DrawText(fish::variety_names[i], static_cast<int>((i % 2) * 640) + 18,
                 static_cast<int>((i / 2) * 360) + 14, 18, {173, 225, 220, 255});
        EndTextureMode();
      }
      export_target(gallery, "betta-varieties-preview.png");
      UnloadRenderTexture(gallery);
      gallery = LoadRenderTexture(1600, 720);
      BeginTextureMode(gallery);
      ClearBackground(BLACK);
      EndTextureMode();
      settings.fish.variety = fish::Variety::Halfmoon;
      for (std::size_t i = 0; i < fish::color_presets().size(); ++i) {
        fish::apply_color_preset(settings.fish, i);
        draw_specimen();
        BeginTextureMode(gallery);
        Camera2D tile{};
        tile.offset = {static_cast<float>((i % 5) * 320), static_cast<float>((i / 5) * 180)};
        tile.zoom = 0.25F;
        BeginMode2D(tile);
        ascii.draw();
        EndMode2D();
        DrawText(fish::color_presets()[i].name, static_cast<int>((i % 5) * 320) + 10,
                 static_cast<int>((i / 5) * 180) + 6, 14, {173, 225, 220, 255});
        EndTextureMode();
      }
      export_target(gallery, "betta-colors-preview.png");
    } catch (const std::exception &e) {
      std::cerr << e.what() << '\n';
      status = 1;
    }
    UnloadRenderTexture(gallery);
  }
  CloseWindow();
  return status;
}
