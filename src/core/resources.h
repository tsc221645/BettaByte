#pragma once
#include <filesystem>
#include <raylib.h>

namespace bettabyte::resources {
inline std::filesystem::path find(const std::filesystem::path &relative) {
  const auto executable = std::filesystem::path(GetApplicationDirectory());
  for (const auto &root :
       {executable, executable / "../share/bettabyte", std::filesystem::current_path()}) {
    const auto candidate = root / relative;
    if (std::filesystem::exists(candidate))
      return candidate;
  }
  return executable / relative;
}
} // namespace bettabyte::resources
