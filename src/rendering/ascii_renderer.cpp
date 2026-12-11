#include "rendering/ascii_renderer.h"
#include "core/resources.h"

#include <algorithm>
#include <array>

namespace bettabyte::rendering {

AsciiRenderer::AsciiRenderer(const int render_width, const int render_height, const int columns,
                             const int rows)
    : scene_(LoadRenderTexture(render_width, render_height)),
      shader_(LoadShader(nullptr, resources::find("shaders/ascii.frag").string().c_str())),
      columns_(columns), rows_(rows) {
  scene_texture_location_ = GetShaderLocation(shader_, "sceneTexture");
  glyph_atlas_location_ = GetShaderLocation(shader_, "glyphAtlas");
  grid_size_location_ = GetShaderLocation(shader_, "gridSize");
  style_location_ = GetShaderLocation(shader_, "style");
  tint_location_ = GetShaderLocation(shader_, "tint");
  background_location_ = GetShaderLocation(shader_, "background");
  const std::array<float, 2> grid_size{static_cast<float>(columns_), static_cast<float>(rows_)};
  SetShaderValue(shader_, grid_size_location_, grid_size.data(), SHADER_UNIFORM_VEC2);
}

void AsciiRenderer::configure(const config::Settings &settings, int width, int height) {
  const int render_height = settings.display.internal_height;
  const int render_width = std::max(1, render_height * width / std::max(1, height));
  if (scene_.texture.width != render_width || scene_.texture.height != render_height) {
    auto replacement = LoadRenderTexture(render_width, render_height);
    if (IsRenderTextureValid(replacement)) {
      UnloadRenderTexture(scene_);
      scene_ = replacement;
    }
  }
  const float cell = static_cast<float>(settings.ascii.cell_size);
  const std::array<float, 2> grid{static_cast<float>(width) / cell,
                                  static_cast<float>(height) / (cell * 1.6F)};
  const std::array<float, 3> style{settings.ascii.brightness, settings.ascii.contrast,
                                   settings.ascii.monochrome ? 1.0F : 0.0F};
  auto color = [](config::Rgb c) {
    return std::array<float, 3>{static_cast<float>(c.r) / 255, static_cast<float>(c.g) / 255,
                                static_cast<float>(c.b) / 255};
  };
  const auto tint = color(settings.ascii.tint), background = color(settings.display.background);
  SetShaderValue(shader_, grid_size_location_, grid.data(), SHADER_UNIFORM_VEC2);
  SetShaderValue(shader_, style_location_, style.data(), SHADER_UNIFORM_VEC3);
  SetShaderValue(shader_, tint_location_, tint.data(), SHADER_UNIFORM_VEC3);
  SetShaderValue(shader_, background_location_, background.data(), SHADER_UNIFORM_VEC3);
}

AsciiRenderer::~AsciiRenderer() {
  UnloadShader(shader_);
  UnloadRenderTexture(scene_);
}

void AsciiRenderer::begin_scene() { BeginTextureMode(scene_); }

void AsciiRenderer::end_scene() { EndTextureMode(); }

void AsciiRenderer::draw() const {
  const Rectangle source{0.0F, 0.0F, static_cast<float>(scene_.texture.width),
                         -static_cast<float>(scene_.texture.height)};
  const Rectangle destination{0.0F, 0.0F, static_cast<float>(GetScreenWidth()),
                              static_cast<float>(GetScreenHeight())};
  BeginShaderMode(shader_);
  // raylib clears additional texture bindings whenever it flushes a render batch.
  // Register both samplers after switching shaders, for every draw.
  SetShaderValueTexture(shader_, scene_texture_location_, scene_.texture);
  SetShaderValueTexture(shader_, glyph_atlas_location_, glyph_atlas_.texture());
  DrawTexturePro(scene_.texture, source, destination, Vector2{0.0F, 0.0F}, 0.0F, WHITE);
  EndShaderMode();
}

} // namespace bettabyte::rendering
