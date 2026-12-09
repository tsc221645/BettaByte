#include "rendering/glyph_atlas.h"

#include <algorithm>
#include <array>
#include <numeric>

namespace bettabyte::rendering {
namespace {

constexpr int kGlyphWidth = 8;
constexpr int kGlyphHeight = 8;
constexpr int kGlyphCount = 10;
using Glyph = std::array<const char *, 7>;

constexpr std::array<Glyph, kGlyphCount> kGlyphs{{
    Glyph{"     ", "     ", "     ", "     ", "     ", "     ", "     "},
    Glyph{"     ", "     ", "     ", "  ## ", "  ## ", "     ", "     "},
    Glyph{"     ", "  ## ", "  ## ", "     ", "  ## ", "  ## ", "     "},
    Glyph{"     ", "     ", "     ", "#####", "     ", "     ", "     "},
    Glyph{"     ", "     ", "#####", "     ", "#####", "     ", "     "},
    Glyph{"     ", "  #  ", "  #  ", "#####", "  #  ", "  #  ", "     "},
    Glyph{"     ", "# # #", " ### ", "#####", " ### ", "# # #", "     "},
    Glyph{" # # ", " # # ", "#####", " # # ", "#####", " # # ", " # # "},
    Glyph{"##  #", "#  # ", "  #  ", " #  #", "#  ##", "     ", "     "},
    Glyph{" ### ", "#   #", "# ###", "# # #", "# ###", "#    ", " ####"},
}};

} // namespace

GlyphAtlas::GlyphAtlas() : glyph_count_(kGlyphCount) {
  std::array<int, kGlyphCount> order{};
  std::iota(order.begin(), order.end(), 0);
  auto coverage = [](int index) {
    int count = 0;
    for (auto row : kGlyphs[static_cast<std::size_t>(index)])
      for (int x = 0; x < 5; ++x)
        if (row[x] == '#')
          ++count;
    return count;
  };
  std::stable_sort(order.begin(), order.end(),
                   [&](int a, int b) { return coverage(a) < coverage(b); });
  Image image = GenImageColor(kGlyphWidth * kGlyphCount, kGlyphHeight, BLANK);
  for (int glyph = 0; glyph < kGlyphCount; ++glyph) {
    for (int y = 0; y < 7; ++y) {
      for (int x = 0; x < 5; ++x) {
        if (kGlyphs[static_cast<std::size_t>(order[static_cast<std::size_t>(glyph)])]
                   [static_cast<std::size_t>(y)][x] == '#') {
          ImageDrawPixel(&image, glyph * kGlyphWidth + x + 1, y, WHITE);
        }
      }
    }
  }
  texture_ = LoadTextureFromImage(image);
  SetTextureFilter(texture_, TEXTURE_FILTER_POINT);
  UnloadImage(image);
}

GlyphAtlas::~GlyphAtlas() {
  if (texture_.id != 0) {
    UnloadTexture(texture_);
  }
}

} // namespace bettabyte::rendering
