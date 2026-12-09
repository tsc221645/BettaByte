#pragma once

#include <raylib.h>

namespace bettabyte::rendering {

class GlyphAtlas final {
 public:
  GlyphAtlas();
  ~GlyphAtlas();

  GlyphAtlas(const GlyphAtlas&) = delete;
  GlyphAtlas& operator=(const GlyphAtlas&) = delete;

  [[nodiscard]] Texture2D texture() const { return texture_; }
  [[nodiscard]] int glyph_count() const { return glyph_count_; }

 private:
  Texture2D texture_{};
  int glyph_count_ = 0;
};

}  // namespace bettabyte::rendering
