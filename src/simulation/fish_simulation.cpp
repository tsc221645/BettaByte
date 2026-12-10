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
        fish_.position.x < center.x ? 0.86F + 0.10F * random_unit() : 0.04F + 0.10F * random_unit();
    target_.x = bounds_min_.x + (bounds_max_.x - bounds_min_.x) * fraction;
  } else if (random_unit() > settings_.activity)
    target_ = (target_ + fish_.position) * 0.5F;
  if (random_unit() < settings_.vertical_activity) {
    // Alternate height bands rather than repeatedly sampling the middle.
    const bool ascend = fish_.position.y < center.y;
    const float fraction = ascend ? 0.88F + 0.10F * random_unit() : 0.02F + 0.10F * random_unit();
    target_.y = bounds_min_.y + (bounds_max_.y - bounds_min_.y) * fraction;
    // Shorter horizontal legs allow climbs/descents instead of endless long laps.
    if (!crossing)
      target_.x = fish_.position.x + (target_.x - fish_.position.x) * 0.55F;
    target_.z = fish_.position.z + (target_.z - fish_.position.z) * 0.5F;
  } else {
    target_.y = fish_.position.y + (target_.y - fish_.position.y) * settings_.vertical_activity;
  }
  if (settings_.mystery_mode) {
    target_ = bounds_min_ + Vec3{(bounds_max_.x - bounds_min_.x) * (0.08F + 0.84F * random_unit()),
                                 (bounds_max_.y - bounds_min_.y) * (0.08F + 0.84F * random_unit()),
                                 (bounds_max_.z - bounds_min_.z) * (0.2F + 0.6F * random_unit())};
    if ((target_ - fish_.position).length() < 1.0F)
      target_.x = fish_.position.x < center.x ? bounds_max_.x * 0.85F + center.x * 0.15F
                                              : bounds_min_.x * 0.85F + center.x * 0.15F;
  }
  cruise_speed_ = 0.55F + random_unit() * 0.4F;
  rest_duration_ = settings_.rest_min + random_unit() * (settings_.rest_max - settings_.rest_min);
  state_time_ = 0.0F;
}

void FishSimulation::configure(const config::Settings::Fish &settings, Vec3 minimum, Vec3 maximum) {
  const bool resized = (minimum - bounds_min_).length_squared() > 0.0001F ||
                       (maximum - bounds_max_).length_squared() > 0.0001F;
  const bool changed_mode = settings_.mystery_mode != settings.mystery_mode;
  settings_ = settings;
  fish_.size = settings.size;
  fish_.animation_intensity = settings.animation;
  if (resized || changed_mode) {
    bounds_min_ = minimum;
    bounds_max_ = maximum;
    fish_.position.x = std::clamp(fish_.position.x, minimum.x, maximum.x);
    fish_.position.y = std::clamp(fish_.position.y, minimum.y, maximum.y);
    fish_.position.z = std::clamp(fish_.position.z, minimum.z, maximum.z);
    choose_target();
    mystery_braking_ = false;
    spin_remaining_ = 0;
    roll_remaining_ = 0;
    fish_.state = FishState::Swimming;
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
  const float previous_speed = fish_.velocity.length();
  auto avoid = [previous_speed](float p, float lo, float hi) {
    // A turn needs room proportional to speed; a fixed half-unit margin was too late.
    const float margin = std::min(0.45F + previous_speed * 1.4F, (hi - lo) * 0.23F);
    return std::max(0.0F, margin - (p - lo)) - std::max(0.0F, margin - (hi - p));
  };
  const Vec3 avoidance{avoid(fish_.position.x, bounds_min_.x, bounds_max_.x),
                       avoid(fish_.position.y, bounds_min_.y, bounds_max_.y),
                       avoid(fish_.position.z, bounds_min_.z, bounds_max_.z)};
  if (settings_.mystery_mode && mystery_braking_ && previous_speed < 0.015F &&
      std::abs(fish_.roll) < 0.005F && std::abs(roll_rate_) < 0.03F) {
    mystery_braking_ = false;
    fish_.state = FishState::Spinning;
    spin_remaining_ = 2 * pi * static_cast<float>(4 + static_cast<int>(random_unit() * 4));
    spin_direction_ = random_unit() < 0.5F ? -1.0F : 1.0F;
    roll_remaining_ = 2 * pi * static_cast<float>(2 + static_cast<int>(random_unit() * 3));
    roll_direction_ = random_unit() < 0.5F ? -1.0F : 1.0F;
    roll_rate_ = 0;
    yaw_rate_ = 0;
  }
  if (fish_.state == FishState::Spinning || mystery_braking_) {
    // Complete the fixed-axis spin (or brake into it) before choosing another stop.
  } else if (fish_.state == FishState::Resting) {
    if (state_time_ > rest_duration_) {
      choose_target();
      fish_.state = FishState::Exploring;
    }
  } else if (delta.length() < 0.45F + previous_speed * 0.25F ||
             state_time_ > 24.0F / settings_.speed) {
    if (settings_.mystery_mode) {
      mystery_braking_ = true;
    } else if (random_unit() < 0.10F + (1 - settings_.activity) * 0.25F) {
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
  const float turn_rate = 1.0F;
  const bool resting = fish_.state == FishState::Resting;
  const bool spinning = fish_.state == FishState::Spinning;
  const float desired_yaw_rate =
      spinning ? spin_direction_ * std::min(9.0F, std::sqrt(40 * spin_remaining_))
      : (resting || mystery_braking_) ? 0.0F
                                      : std::clamp(yaw_error * 1.6F, -turn_rate, turn_rate);
  yaw_rate_ = approach(yaw_rate_, desired_yaw_rate,
                       (spinning || std::abs(yaw_rate_) > turn_rate ? 24.0F : 1.4F) * dt);
  float angle_step = yaw_rate_ * dt;
  if (spinning) {
    angle_step = spin_direction_ * std::min(std::abs(angle_step), spin_remaining_);
    spin_remaining_ = std::max(0.0F, spin_remaining_ - std::abs(angle_step));
  }
  yaw_ = std::remainder(yaw_ + angle_step, 2 * pi);
  const float desired_roll_rate =
      spinning ? roll_direction_ * std::min(8.0F, std::sqrt(40 * roll_remaining_))
               : std::clamp(-fish_.roll * 5, -4.0F, 4.0F);
  roll_rate_ = approach(roll_rate_, desired_roll_rate, 24 * dt);
  float roll_step = roll_rate_ * dt;
  if (spinning) {
    roll_step = roll_direction_ * std::min(std::abs(roll_step), roll_remaining_);
    roll_remaining_ = std::max(0.0F, roll_remaining_ - std::abs(roll_step));
  } else if (roll_step * fish_.roll < 0 && std::abs(roll_step) > std::abs(fish_.roll)) {
    roll_step = -fish_.roll;
    roll_rate_ = 0;
  }
  fish_.roll = std::remainder(fish_.roll + roll_step, 2 * pi);
  const float desired_pitch =
      (resting || spinning || mystery_braking_)
          ? 0.0F
          : std::clamp(std::atan2(delta.y, std::sqrt(delta.x * delta.x + delta.z * delta.z)),
                       -fish::maximum_swim_pitch, fish::maximum_swim_pitch);
  pitch_rate_ =
      approach(pitch_rate_, std::clamp((desired_pitch - pitch_) * 2.1F, -0.48F, 0.48F), 0.8F * dt);
  pitch_ =
      std::clamp(pitch_ + pitch_rate_ * dt, -fish::maximum_swim_pitch, fish::maximum_swim_pitch);
  fish_.forward = {std::cos(yaw_) * std::cos(pitch_), std::sin(pitch_),
                   std::sin(yaw_) * std::cos(pitch_)};
  // Gentle propulsion pulses followed by a glide, with slower turns and hover periods.
  const float pulse = 0.5F + 0.5F * std::sin(fish_.swim_phase * 2.0F);
  const float alignment = std::max(0.30F, std::cos(yaw_error));
  const float desired_speed = (spinning || mystery_braking_) ? 0.0F
                              : resting
                                  ? 0.008F
                                  : cruise_speed_ * (0.64F + 0.36F * pulse * pulse) * alignment *
                                        settings_.speed * std::clamp(distance / 0.9F, 0.5F, 1.0F);
  const float speed = spinning ? 0.0F : approach(fish_.velocity.length(), desired_speed, 0.4F * dt);
  fish_.velocity = fish_.forward * speed;
  fish_.position += fish_.velocity * dt;
  const float effort =
      spinning ? 0.7F
      : resting
          ? 0.08F
          : std::clamp(speed / 0.85F + std::max(0.0F, speed - previous_speed) * 18, 0.1F, 1.0F);
  const float blend = 1 - std::exp(-3.0F * dt);
  fish_.swim_effort += (effort - fish_.swim_effort) * blend;
  fish_.turn_bend += (std::clamp(yaw_rate_ / turn_rate, -1.0F, 1.0F) - fish_.turn_bend) * blend;
  fish_.bank += (std::clamp(-yaw_rate_ * speed * 0.12F, -0.07F, 0.07F) - fish_.bank) * blend;
  fish_.swim_phase += dt * (1.2F + fish_.swim_effort * 5.2F);

  // Safety envelope for rare target overshoots; steering starts well inside it.
  fish_.position.x = std::clamp(fish_.position.x, bounds_min_.x, bounds_max_.x);
  fish_.position.y = std::clamp(fish_.position.y, bounds_min_.y, bounds_max_.y);
  fish_.position.z = std::clamp(fish_.position.z, bounds_min_.z, bounds_max_.z);
  if (spinning && spin_remaining_ <= 0 && roll_remaining_ <= 0 && std::abs(yaw_rate_) < 0.03F &&
      std::abs(roll_rate_) < 0.03F) {
    fish_.roll = 0;
    fish_.state = FishState::Exploring;
    choose_target();
  }
}
} // namespace bettabyte::simulation
