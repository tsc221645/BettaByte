#pragma once

#include <raylib.h>

#include "rendering/glyph_atlas.h"

namespace bettabyte::rendering {

class AsciiRenderer final {
 public:
  AsciiRenderer(int render_width, int render_height, int columns, int rows);
  ~AsciiRenderer();

  AsciiRenderer(const AsciiRenderer&) = delete;
  AsciiRenderer& operator=(const AsciiRenderer&) = delete;

  void begin_scene();
  void end_scene();
  void draw() const;

 private:
  RenderTexture2D scene_{};
  Shader shader_{};
  GlyphAtlas glyph_atlas_;
  int columns_ = 0;
  int rows_ = 0;
  int scene_texture_location_ = -1;
  int glyph_atlas_location_ = -1;
  int grid_size_location_ = -1;
};

}  // namespace bettabyte::rendering
