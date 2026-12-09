#include <cassert>

#include "core/version.h"

int main() {
  assert(bettabyte::kMajorVersion == 0);
  assert(bettabyte::kMinorVersion == 1);
  assert(bettabyte::kPatchVersion == 0);
  assert(bettabyte::kVersion[0] == '0');
  return 0;
}
