#include "rendering/capture.h"
#include <chrono>
#include <ctime>
#include <exception>
#include <raylib.h>

namespace bettabyte::rendering {
bool save_capture(const std::filesystem::path &destination, std::string &error) {
  error.clear();
  try {
    if (!destination.parent_path().empty())
      std::filesystem::create_directories(destination.parent_path());
    auto frame = LoadImageFromScreen();
    if (!IsImageValid(frame)) {
      error = "No se pudo leer la imagen de la aplicacion.";
      return false;
    }
    const bool saved = ExportImage(frame, destination.string().c_str());
    UnloadImage(frame);
    if (!saved) {
      error = "No se pudo guardar la captura.";
      return false;
    }
    return true;
  } catch (const std::exception &e) {
    error = e.what();
    return false;
  }
}
std::filesystem::path personal_capture_path() {
  const auto now = std::chrono::system_clock::now();
  const auto seconds = std::chrono::system_clock::to_time_t(now);
  std::tm utc{};
#ifdef _WIN32
  gmtime_s(&utc, &seconds);
#else
  gmtime_r(&seconds, &utc);
#endif
  char date[32]{};
  std::strftime(date, sizeof(date), "%Y%m%d-%H%M%S", &utc);
  const auto millis =
      std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count() % 1000;
  return std::filesystem::path("captures") /
         (std::string("bettabyte-") + date + "-" + std::to_string(millis) + ".png");
}
} // namespace bettabyte::rendering
