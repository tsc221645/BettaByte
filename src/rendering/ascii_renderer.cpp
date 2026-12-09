#include "rendering/ascii_renderer.h"

#include <array>

namespace bettabyte::rendering {

AsciiRenderer::AsciiRenderer(const int render_width, const int render_height, const int columns,
                             const int rows)
    : scene_(LoadRenderTexture(render_width, render_height)),
      shader_(LoadShader(nullptr, "shaders/ascii.frag")), columns_(columns), rows_(rows) {
  scene_texture_location_ = GetShaderLocation(shader_, "sceneTexture");
  glyph_atlas_location_ = GetShaderLocation(shader_, "glyphAtlas");
  grid_size_location_ = GetShaderLocation(shader_, "gridSize");
  const std::array<float, 2> grid_size{static_cast<float>(columns_), static_cast<float>(rows_)};
  SetShaderValue(shader_, grid_size_location_, grid_size.data(), SHADER_UNIFORM_VEC2);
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
