#include <cassert>
#include <cmath>

#include "core/version.h"
#include "simulation/fish_simulation.h"

int main() {
  assert(bettabyte::kMajorVersion == 0);
  assert(bettabyte::kMinorVersion == 1);
  assert(bettabyte::kPatchVersion == 0);
  assert(bettabyte::kVersion[0] == '0');

  bettabyte::simulation::FishSimulation first(42U);
  bettabyte::simulation::FishSimulation second(42U);
  for (int step = 0; step < 600; ++step) {
    first.update(1.0F / 60.0F);
    second.update(1.0F / 60.0F);
  }
  const auto &first_fish = first.fish();
  const auto &second_fish = second.fish();
  assert(std::abs(first_fish.position.x - second_fish.position.x) < 0.00001F);
  assert(std::abs(first_fish.position.y - second_fish.position.y) < 0.00001F);
  assert(std::abs(first_fish.position.z - second_fish.position.z) < 0.00001F);
  assert(first_fish.position.x > -3.5F && first_fish.position.x < 3.5F);
  assert(first_fish.position.y > -0.35F && first_fish.position.y < 2.9F);
  assert(first_fish.position.z > -3.5F && first_fish.position.z < 3.5F);
  bool rested = false;
  bool moved = false;
  for (int step = 0; step < 36000; ++step) {
    const auto previous = first.fish();
    first.update(1.0F / 60.0F);
    const auto &fish = first.fish();
    rested = rested || fish.state == bettabyte::simulation::FishState::Resting;
    moved = moved || fish.velocity.length() > 0.2F;
    assert(std::isfinite(fish.position.x));
    assert(fish.position.x >= -3.4F && fish.position.x <= 3.4F);
    assert(fish.position.y >= -0.25F && fish.position.y <= 2.8F);
    assert(fish.position.z >= -3.4F && fish.position.z <= 3.4F);
    assert((fish.forward - previous.forward).length() < 0.02F);
    assert((fish.velocity - previous.velocity).length() < 0.02F);
    assert(std::abs(fish.forward.length() - 1.0F) < 0.0001F);
  }
  assert(rested && moved);
  return 0;
}
