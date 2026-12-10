#pragma once

#include "config/settings.h"
#include "simulation/vector3.h"

namespace bettabyte::simulation {

enum class FishState { Idle, Exploring, Swimming, Resting, AvoidingObstacle, Spinning };

struct Fish final {
  int id = 1;
  Vec3 position{};
  Vec3 velocity{};
  Vec3 forward{1.0F, 0.0F, 0.0F};
  float size = 1.0F;
  float animation_time = 0.0F;
  float swim_phase = 0.0F;
  float personality = 0.65F;
  float animation_intensity = 1.0F;
  float swim_effort = 0.35F;
  float turn_bend = 0.0F;
  float bank = 0.0F;
  float roll = 0.0F;
  FishState state = FishState::Swimming;
};

class FishSimulation final {
public:
  explicit FishSimulation(unsigned int seed = 1337U);

  void update(float delta_seconds);
  void configure(const config::Settings::Fish &settings, Vec3 minimum, Vec3 maximum);
  [[nodiscard]] const Fish &fish() const { return fish_; }

private:
  float random_unit();
  void choose_target();

  Fish fish_{};
  Vec3 bounds_min_{-3.4F, -0.25F, -3.4F};
  Vec3 bounds_max_{3.4F, 2.8F, 3.4F};
  unsigned int seed_ = 1337U;
  float elapsed_ = 0.0F;
  Vec3 target_{};
  float state_time_ = 0.0F;
  float yaw_ = 0.0F;
  float pitch_ = 0.0F;
  float yaw_rate_ = 0.0F, pitch_rate_ = 0.0F;
  config::Settings::Fish settings_{};
  float rest_duration_ = 2.0F;
  float cruise_speed_ = 0.5F;
  unsigned int journey_ = 0;
  bool mystery_braking_ = false;
  float spin_remaining_ = 0, spin_direction_ = 1;
  float roll_remaining_ = 0, roll_rate_ = 0, roll_direction_ = 1;
};

} // namespace bettabyte::simulation
