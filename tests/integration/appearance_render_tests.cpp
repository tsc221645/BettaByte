#include "fish/color_presets.h"
#include "rendering/ascii_renderer.h"
#include "rendering/betta.h"
#include "rendering/plants.h"
#include <algorithm>
#include <cmath>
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
      UnloadRenderTexture(gallery);
      gallery = LoadRenderTexture(1280, 1440);
      BeginTextureMode(gallery);
      ClearBackground(BLACK);
      EndTextureMode();
      const Camera3D plant_camera{{0, 0, 7.3F}, {0, 0, 0}, {0, 1, 0}, 40, CAMERA_PERSPECTIVE};
      config::Settings::Plants collection;
      collection.sway = 0;
      for (std::size_t i = 0; i < plants::species_ids.size(); ++i) {
        config::Settings::Plant plant;
        plant.species = static_cast<plants::Species>(i);
        plant.x = 0.08F + 0.12F * static_cast<float>(i);
        plant.y = 0.94F;
        plant.size = 1.1F;
        collection.items.push_back(plant);
      }
      auto capture_plants = [&](float distance) {
        const Camera3D view{{0, 0, distance}, {0, 0, 0}, {0, 1, 0}, 40, CAMERA_PERSPECTIVE};
        ascii.begin_scene();
        ClearBackground(BLACK);
        BeginMode3D(view);
        rendering::draw_plants(collection, distance, 1280.0F / 720, 1.2F);
        EndMode3D();
        ascii.end_scene();
        const auto target = LoadRenderTexture(1280, 720);
        BeginTextureMode(target);
        ClearBackground(BLACK);
        ascii.draw();
        EndTextureMode();
        auto image = LoadImageFromTexture(target.texture);
        UnloadRenderTexture(target);
        return image;
      };
      auto near_image = capture_plants(7.3F), far_image = capture_plants(15.5F);
      auto near_pixels = LoadImageColors(near_image), far_pixels = LoadImageColors(far_image);
      int visible = 0, changed = 0;
      for (int i = 0; i < near_image.width * near_image.height; ++i) {
        const auto a = near_pixels[i], b = far_pixels[i];
        if (a.r > 15 || a.g > 15 || a.b > 15 || b.r > 15 || b.g > 15 || b.b > 15)
          ++visible;
        if (std::abs(static_cast<int>(a.r) - b.r) > 10 ||
            std::abs(static_cast<int>(a.g) - b.g) > 10 ||
            std::abs(static_cast<int>(a.b) - b.b) > 10)
          ++changed;
      }
      UnloadImageColors(near_pixels);
      UnloadImageColors(far_pixels);
      UnloadImage(near_image);
      UnloadImage(far_image);
      if (visible < 5000 || changed * 100 > visible * 2)
        throw std::runtime_error("Plant raster size changed with fish framing");
      std::cout << "Plant camera regression: " << changed << " changed pixels / " << visible
                << " visible pixels\n";
      for (std::size_t i = 0; i < plants::species_ids.size(); ++i) {
        config::Settings::Plant plant;
        plant.species = static_cast<plants::Species>(i);
        plant.x = 0.5F;
        plant.y = 0.88F;
        float height = 0;
        for (const auto &t : plants::mesh(plant.species))
          height = std::max({height, t.a.y, t.b.y, t.c.y});
        const auto framing = plants::place(plant.x, plant.y, 1, plant.depth, 7.3F, 1280.0F / 720);
        plant.size = 3.5F / (height * framing.scale);
        config::Settings::Plants vegetation;
        vegetation.items.push_back(plant);
        ascii.begin_scene();
        ClearBackground(BLACK);
        BeginMode3D(plant_camera);
        rendering::draw_plants(vegetation, 7.3F, 1280.0F / 720, 1.2F);
        EndMode3D();
        ascii.end_scene();
        BeginTextureMode(gallery);
        Camera2D tile{};
        tile.offset = {static_cast<float>((i % 2) * 640), static_cast<float>((i / 2) * 360)};
        tile.zoom = 0.5F;
        BeginMode2D(tile);
        ascii.draw();
        EndMode2D();
        DrawText(plants::species_names[i], static_cast<int>((i % 2) * 640) + 18,
                 static_cast<int>((i / 2) * 360) + 14, 18, {173, 225, 220, 255});
        EndTextureMode();
      }
      export_target(gallery, "water-plants-preview.png");
      UnloadRenderTexture(gallery);
      gallery = LoadRenderTexture(1280, 720);
      BeginTextureMode(gallery);
      ClearBackground(BLACK);
      EndTextureMode();
      settings.fish = config::Settings{}.fish;
      const char *roll_labels[]{"ROLL 0", "ROLL 90", "ROLL 180", "ROLL 270"};
      for (int i = 0; i < 4; ++i) {
        specimen.roll = static_cast<float>(i) * PI * 0.5F;
        draw_specimen();
        BeginTextureMode(gallery);
        Camera2D tile{};
        tile.offset = {static_cast<float>((i % 2) * 640), static_cast<float>((i / 2) * 360)};
        tile.zoom = 0.5F;
        BeginMode2D(tile);
        ascii.draw();
        EndMode2D();
        DrawText(roll_labels[i], (i % 2) * 640 + 18, (i / 2) * 360 + 14, 18, {173, 225, 220, 255});
        EndTextureMode();
      }
      export_target(gallery, "betta-rolls-preview.png");
    } catch (const std::exception &e) {
      std::cerr << e.what() << '\n';
      status = 1;
    }
    UnloadRenderTexture(gallery);
  }
  CloseWindow();
  return status;
}
