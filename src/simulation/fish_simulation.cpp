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
  const Vec3 extent = (bounds_max_ - bounds_min_) * (0.35F + 0.55F * settings_.roaming);
  target_ = center + Vec3{(random_unit() - 0.5F) * extent.x, (random_unit() - 0.5F) * extent.y,
                          (random_unit() - 0.5F) * extent.z};
  const bool crossing = (journey_++ % 3U) != 2U && random_unit() < settings_.roaming;
  if (crossing) {
    const float fraction =
        fish_.position.x < center.x ? 0.78F + 0.12F * random_unit() : 0.10F + 0.12F * random_unit();
    target_.x = bounds_min_.x + (bounds_max_.x - bounds_min_.x) * fraction;
  } else if (random_unit() > settings_.activity)
    target_ = (target_ + fish_.position) * 0.5F;
  if (random_unit() < settings_.vertical_activity) {
    // Alternate height bands rather than repeatedly sampling the middle.
    const bool ascend = fish_.position.y < center.y;
    const float fraction = ascend ? 0.72F + 0.18F * random_unit() : 0.10F + 0.18F * random_unit();
    target_.y = bounds_min_.y + (bounds_max_.y - bounds_min_.y) * fraction;
    // Shorter horizontal legs allow climbs/descents instead of endless long laps.
    if (!crossing)
      target_.x = fish_.position.x + (target_.x - fish_.position.x) * 0.55F;
    target_.z = fish_.position.z + (target_.z - fish_.position.z) * 0.5F;
  } else {
    target_.y = fish_.position.y + (target_.y - fish_.position.y) * settings_.vertical_activity;
  }
  cruise_speed_ = 0.55F + random_unit() * 0.4F;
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
    const float margin = std::min(0.5F, (hi - lo) * 0.12F);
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
  } else if (delta.length() < 0.3F || state_time_ > 24.0F / settings_.speed) {
    if (random_unit() < 0.2F + (1 - settings_.activity) * 0.45F) {
      fish_.state = FishState::Resting;
      state_time_ = 0.0F;
    } else {
      choose_target();
      fish_.state = FishState::Swimming;
    }
  }
  // A new target may have been selected when leaving a rest.
  delta = target_ - fish_.position;
  const float distance = delta.length();
  delta += avoidance * 5.0F;

  // Turn the heading first: thrust always follows the body instead of sliding sideways.
  const float desired_yaw = std::atan2(delta.z, delta.x);
  const float yaw_error = std::remainder(desired_yaw - yaw_, 2.0F * pi);
  const float turn_rate = 0.85F;
  const bool resting = fish_.state == FishState::Resting;
  const float desired_yaw_rate =
      resting ? 0.0F : std::clamp(yaw_error * 1.6F, -turn_rate, turn_rate);
  yaw_rate_ = approach(yaw_rate_, desired_yaw_rate, 1.4F * dt);
  yaw_ += yaw_rate_ * dt;
  const float desired_pitch =
      resting ? 0.0F
              : std::clamp(std::atan2(delta.y, std::sqrt(delta.x * delta.x + delta.z * delta.z)),
                           -fish::maximum_swim_pitch, fish::maximum_swim_pitch);
  pitch_rate_ =
      approach(pitch_rate_, std::clamp((desired_pitch - pitch_) * 1.8F, -0.4F, 0.4F), 0.8F * dt);
  pitch_ =
      std::clamp(pitch_ + pitch_rate_ * dt, -fish::maximum_swim_pitch, fish::maximum_swim_pitch);
  fish_.forward = {std::cos(yaw_) * std::cos(pitch_), std::sin(pitch_),
                   std::sin(yaw_) * std::cos(pitch_)};
  // Gentle propulsion pulses followed by a glide, with slower turns and hover periods.
  const float pulse = 0.5F + 0.5F * std::sin(fish_.swim_phase * 0.65F);
  const float alignment = std::max(0.15F, std::cos(yaw_error));
  const float desired_speed = resting
                                  ? 0.008F
                                  : cruise_speed_ * (0.78F + 0.22F * pulse) * alignment *
                                        settings_.speed * std::clamp(distance / 0.9F, 0.25F, 1.0F);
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
