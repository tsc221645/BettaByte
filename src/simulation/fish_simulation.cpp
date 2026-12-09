#include "simulation/fish_simulation.h"

#include <algorithm>
#include <cmath>

namespace bettabyte::simulation {
namespace {
constexpr float pi = 3.14159265F;
float approach(float current, float target, float limit) {
  return current + std::clamp(target - current, -limit, limit);
}
} // namespace

float FishSimulation::random_unit() {
  seed_ = seed_ * 1664525U + 1013904223U;
  return static_cast<float>(seed_ >> 8U) / 16777216.0F;
}

void FishSimulation::choose_target() {
  const Vec3 center = (bounds_min_ + bounds_max_) * 0.5F;
  const Vec3 extent = (bounds_max_ - bounds_min_) * 0.78F;
  target_ = center + Vec3{(random_unit() - 0.5F) * extent.x, (random_unit() - 0.5F) * extent.y,
                          (random_unit() - 0.5F) * extent.z};
  if (random_unit() > settings_.activity)
    target_ = (target_ + fish_.position) * 0.5F;
  cruise_speed_ = 0.38F + random_unit() * 0.38F;
  rest_duration_ = settings_.rest_min + random_unit() * (settings_.rest_max - settings_.rest_min);
  state_time_ = 0.0F;
}

void FishSimulation::configure(const config::Settings::Fish &settings, Vec3 minimum, Vec3 maximum) {
  const bool resized = (minimum - bounds_min_).length_squared() > 0.0001F ||
                       (maximum - bounds_max_).length_squared() > 0.0001F;
  settings_ = settings;
  fish_.size = settings.size;
  fish_.animation_intensity = settings.animation;
  if (resized) {
    bounds_min_ = minimum;
    bounds_max_ = maximum;
    fish_.position.x = std::clamp(fish_.position.x, minimum.x, maximum.x);
    fish_.position.y = std::clamp(fish_.position.y, minimum.y, maximum.y);
    fish_.position.z = std::clamp(fish_.position.z, minimum.z, maximum.z);
    choose_target();
  }
}

FishSimulation::FishSimulation(unsigned int seed) : seed_(seed) {
  fish_.position = {-0.5F, 0.8F, 0.0F};
  fish_.velocity = {0.25F, 0.0F, 0.0F};
  choose_target();
}

void FishSimulation::update(float delta_seconds) {
  if (!std::isfinite(delta_seconds) || delta_seconds <= 0.0F)
    return;
  const float dt = std::min(delta_seconds, 0.1F);
  elapsed_ += dt;
  state_time_ += dt;
  fish_.animation_time += dt;

  Vec3 delta = target_ - fish_.position;
  // Anticipate walls before reaching them; the hard envelope is only a fallback.
  auto avoid = [](float p, float lo, float hi) {
    constexpr float margin = 0.65F;
    return std::max(0.0F, margin - (p - lo)) - std::max(0.0F, margin - (hi - p));
  };
  const Vec3 avoidance{avoid(fish_.position.x, bounds_min_.x, bounds_max_.x),
                       avoid(fish_.position.y, bounds_min_.y, bounds_max_.y),
                       avoid(fish_.position.z, bounds_min_.z, bounds_max_.z)};
  if (fish_.state == FishState::Resting) {
    if (state_time_ > rest_duration_) {
      choose_target();
      fish_.state = FishState::Exploring;
    }
  } else if (delta.length() < 0.35F || state_time_ > 18.0F / settings_.speed) {
    fish_.state = FishState::Resting;
    state_time_ = 0.0F;
  }
  delta += avoidance * 5.0F;

  // Turn the heading first: thrust always follows the body instead of sliding sideways.
  const float desired_yaw = std::atan2(delta.z, delta.x);
  const float yaw_error = std::remainder(desired_yaw - yaw_, 2.0F * pi);
  const float turn_rate = 0.85F;
  const bool resting = fish_.state == FishState::Resting;
  if (!resting) {
    yaw_ += std::clamp(yaw_error, -turn_rate * dt, turn_rate * dt);
    const float desired_pitch = std::clamp(
        std::atan2(delta.y, std::sqrt(delta.x * delta.x + delta.z * delta.z)), -0.32F, 0.32F);
    pitch_ = approach(pitch_, desired_pitch, 0.25F * dt);
  }
  fish_.forward = {std::cos(yaw_) * std::cos(pitch_), std::sin(pitch_),
                   std::sin(yaw_) * std::cos(pitch_)};
  // Gentle propulsion pulses followed by a glide, with slower turns and hover periods.
  const float pulse = 0.5F + 0.5F * std::sin(fish_.swim_phase * 0.65F);
  const float alignment = std::max(0.15F, std::cos(yaw_error));
  const float desired_speed =
      resting ? 0.008F : cruise_speed_ * (0.65F + 0.35F * pulse) * alignment * settings_.speed;
  const float speed = approach(fish_.velocity.length(), desired_speed, 0.4F * dt);
  fish_.velocity = fish_.forward * speed;
  fish_.position += fish_.velocity * dt;
  fish_.swim_phase += dt * (2.4F + speed * 8.0F);

  // Safety envelope for rare target overshoots; steering starts well inside it.
  fish_.position.x = std::clamp(fish_.position.x, bounds_min_.x, bounds_max_.x);
  fish_.position.y = std::clamp(fish_.position.y, bounds_min_.y, bounds_max_.y);
  fish_.position.z = std::clamp(fish_.position.z, bounds_min_.z, bounds_max_.z);
}
} // namespace bettabyte::simulation
