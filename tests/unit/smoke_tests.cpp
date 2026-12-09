#ifdef NDEBUG
#undef NDEBUG // These test assertions must also execute in Release builds.
#endif
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>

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
  bettabyte::simulation::FishSimulation screen_fish(1337U);
  bettabyte::config::Settings::Fish options;
  const bettabyte::simulation::Vec3 minimum{-3.5F, -1.4F, -0.8F}, maximum{3.5F, 0.5F, 0.8F};
  screen_fish.configure(options, minimum, maximum);
  float left = 0, right = 0, low = 0, high = 0;
  for (int step = 0; step < 36000; ++step) {
    screen_fish.update(1.0F / 60.0F);
    const auto p = screen_fish.fish().position;
    assert(p.x >= minimum.x && p.x <= maximum.x);
    assert(p.y >= minimum.y && p.y <= maximum.y);
    assert(p.z >= minimum.z && p.z <= maximum.z);
    left = std::min(left, p.x);
    right = std::max(right, p.x);
    low = std::min(low, p.y);
    high = std::max(high, p.y);
  }
  assert(right - left > 3.0F && high - low > 0.5F);
  const auto before_style = screen_fish.fish();
  options.body = {230, 70, 90};
  screen_fish.configure(options, minimum, maximum);
  assert((screen_fish.fish().position - before_style.position).length_squared() == 0);
  assert(screen_fish.fish().swim_phase == before_style.swim_phase);
  auto vertical_range = [&](float activity) {
    bettabyte::simulation::FishSimulation specimen(1337U);
    auto preferences = options;
    preferences.vertical_activity = activity;
    specimen.configure(preferences, minimum, maximum);
    float lower = maximum.y, upper = minimum.y;
    for (int i = 0; i < 24000; ++i) {
      const auto before = specimen.fish();
      specimen.update(1.0F / 60.0F);
      const auto &current = specimen.fish();
      assert((current.forward - before.forward).length() < 0.02F);
      assert(current.position.y >= minimum.y && current.position.y <= maximum.y);
      assert(std::abs(current.forward.y) <=
             std::sin(bettabyte::fish::maximum_swim_pitch) + 0.0001F);
      if (i > 1800) {
        lower = std::min(lower, current.position.y);
        upper = std::max(upper, current.position.y);
      }
    }
    return upper - lower;
  };
  const float calm_vertical = vertical_range(0), active_vertical = vertical_range(1);
  std::cout << "Vertical travel (world units), calm=" << calm_vertical
            << ", active=" << active_vertical << std::endl;
  assert(active_vertical > 1.0F && active_vertical > calm_vertical + 0.2F);
  auto horizontal_range = [&](float roaming) {
    bettabyte::simulation::FishSimulation specimen(1337U);
    auto preferences = options;
    preferences.roaming = roaming;
    specimen.configure(preferences, minimum, maximum);
    float lower = maximum.x, upper = minimum.x;
    int moving_steps = 0;
    for (int i = 0; i < 36000; ++i) {
      specimen.update(1.0F / 60.0F);
      const auto &current = specimen.fish();
      lower = std::min(lower, current.position.x);
      upper = std::max(upper, current.position.x);
      moving_steps += current.velocity.length() > 0.1F ? 1 : 0;
    }
    std::cout << "Roaming=" << roaming << ", horizontal range=" << upper - lower
              << ", moving steps=" << moving_steps << '\n';
    if (roaming == 1)
      assert(moving_steps > 25200);
    return upper - lower;
  };
  const float local_range = horizontal_range(0), wide_range = horizontal_range(1);
  assert(wide_range > 4.5F && wide_range > local_range + 1.0F);
  return 0;
}
