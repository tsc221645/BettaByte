#include "core/application.h"
#ifdef _WIN32
#include <cstdlib>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace {
int run_application(int argc, char **argv) {
  const bettabyte::Application application;
  return application.run(argc, argv);
}
} // namespace

int main(int argc, char **argv) { return run_application(argc, argv); }

#ifdef _WIN32
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) { return run_application(__argc, __argv); }
#endif
