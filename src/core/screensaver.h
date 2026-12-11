#pragma once
#include <cstdint>
#include <filesystem>
namespace bettabyte {
class ScreensaverGroup {
public:
  ScreensaverGroup() = default;
  ScreensaverGroup(const ScreensaverGroup &) = delete;
  ScreensaverGroup &operator=(const ScreensaverGroup &) = delete;
  ~ScreensaverGroup();
  bool start(const std::filesystem::path &settings, int count, int current, unsigned int seed,
             bool use_profiles);

private:
  void *job_ = nullptr;
};
std::uint32_t last_desktop_input();
bool open_monitor_aquariums(int count);
bool attach_preview(void *window, std::uintptr_t parent);
bool preview_alive(std::uintptr_t parent);
} // namespace bettabyte
