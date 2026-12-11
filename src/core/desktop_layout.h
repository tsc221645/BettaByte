#pragma once
#include <algorithm>
#include <span>

namespace bettabyte {
struct DesktopBounds {
  int x = 0, y = 0, width = 0, height = 0;
  bool operator==(const DesktopBounds &) const = default;
};
inline DesktopBounds desktop_bounds(std::span<const DesktopBounds> monitors) {
  if (monitors.empty())
    return {};
  int left = monitors.front().x, top = monitors.front().y;
  int right = left, bottom = top;
  for (const auto &m : monitors) {
    left = std::min(left, m.x);
    top = std::min(top, m.y);
    right = std::max(right, m.x + m.width);
    bottom = std::max(bottom, m.y + m.height);
  }
  return {left, top, right - left, bottom - top};
}
} // namespace bettabyte
