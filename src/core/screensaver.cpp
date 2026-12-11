#include "core/screensaver.h"
#include "config/settings.h"
#include <string>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
namespace bettabyte {
bool open_monitor_aquariums(int count) {
#ifdef _WIN32
  std::wstring module(32768, L'\0');
  const auto length = GetModuleFileNameW(nullptr, module.data(), static_cast<DWORD>(module.size()));
  if (!length || length >= module.size())
    return false;
  module.resize(length);
  for (int index = 1; index <= count; ++index) {
    auto command = L"\"" + module + L"\" --monitor " + std::to_wstring(index) +
                   L" --profile monitor-" + std::to_wstring(index) + L" --seed " +
                   std::to_wstring(1337 + index);
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(module.c_str(), command.data(), nullptr, nullptr, FALSE, 0, nullptr,
                        nullptr, &startup, &process))
      return false;
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
  }
  return true;
#else
  (void)count;
  return false;
#endif
}
ScreensaverGroup::~ScreensaverGroup() {
#ifdef _WIN32
  if (job_)
    CloseHandle(static_cast<HANDLE>(job_));
#endif
}
std::uint32_t last_desktop_input() {
#ifdef _WIN32
  LASTINPUTINFO input{sizeof(LASTINPUTINFO), 0};
  return GetLastInputInfo(&input) ? input.dwTime : 0;
#else
  return 0;
#endif
}
bool ScreensaverGroup::start(const std::filesystem::path &settings, int count, int current,
                             unsigned int seed, bool use_profiles) {
#ifdef _WIN32
  if (count <= 1)
    return true;
  std::wstring module(32768, L'\0');
  const auto length = GetModuleFileNameW(nullptr, module.data(), static_cast<DWORD>(module.size()));
  if (!length || length >= module.size())
    return false;
  module.resize(length);
  job_ = CreateJobObjectW(nullptr, nullptr);
  if (!job_)
    return false;
  JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
  limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
  if (!SetInformationJobObject(static_cast<HANDLE>(job_), JobObjectExtendedLimitInformation,
                               &limits, sizeof(limits)))
    return false;
  // Windows argument quoting, including trailing backslashes before the closing quote.
  auto quote = [](const std::wstring &value) {
    std::wstring result = L"\"";
    std::size_t slashes = 0;
    for (const auto c : value) {
      if (c == L'\\') {
        ++slashes;
        continue;
      }
      result.append(slashes * (c == L'"' ? 2 : 1), L'\\');
      slashes = 0;
      if (c == L'"')
        result += L'\\';
      result += c;
    }
    result.append(slashes * 2, L'\\');
    return result + L'"';
  };
  for (int monitor = 0; monitor < count; ++monitor) {
    if (monitor == current)
      continue;
    auto path = settings;
    const auto profile = config::profile_settings_path("monitor-" + std::to_string(monitor + 1));
    if (use_profiles && std::filesystem::exists(profile))
      path = profile;
    auto command = quote(module) + L" /s --screensaver-child --monitor " +
                   std::to_wstring(monitor + 1) + L" --config " + quote(path.wstring()) +
                   L" --seed " + std::to_wstring(seed + static_cast<unsigned int>(monitor));
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(module.c_str(), command.data(), nullptr, nullptr, FALSE,
                        CREATE_SUSPENDED | CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process))
      return false;
    const bool assigned =
        AssignProcessToJobObject(static_cast<HANDLE>(job_), process.hProcess) != 0;
    const bool resumed = assigned && ResumeThread(process.hThread) != static_cast<DWORD>(-1);
    if (!resumed)
      TerminateProcess(process.hProcess, 1);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    if (!resumed)
      return false;
  }
  return true;
#else
  (void)settings;
  (void)count;
  (void)current;
  (void)seed;
  (void)use_profiles;
  return count <= 1;
#endif
}
bool preview_alive(std::uintptr_t parent) {
#ifdef _WIN32
  return IsWindow(reinterpret_cast<HWND>(parent)) != 0;
#else
  (void)parent;
  return false;
#endif
}
bool attach_preview(void *window, std::uintptr_t parent) {
#ifdef _WIN32
  if (!preview_alive(parent))
    return false;
  const auto child = static_cast<HWND>(window), host = reinterpret_cast<HWND>(parent);
  SetLastError(0);
  if (!SetWindowLongPtrW(child, GWL_STYLE, WS_CHILD | WS_VISIBLE) && GetLastError() != 0)
    return false;
  SetLastError(0);
  if (!SetParent(child, host) && GetLastError() != 0)
    return false;
  RECT bounds{};
  return GetClientRect(host, &bounds) &&
         MoveWindow(child, 0, 0, bounds.right, bounds.bottom, TRUE) && GetParent(child) == host;
#else
  (void)window;
  (void)parent;
  return false;
#endif
}
} // namespace bettabyte
