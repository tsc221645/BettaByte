#pragma once

#include "simulation/vector3.h"

namespace bettabyte::simulation {

enum class FishState { Idle, Exploring, Swimming, Resting, AvoidingObstacle };

struct Fish final {
  int id = 1;
  Vec3 position{};
  Vec3 velocity{};
  Vec3 forward{1.0F, 0.0F, 0.0F};
  float size = 1.0F;
  float animation_time = 0.0F;
  float swim_phase = 0.0F;
  float personality = 0.65F;
  FishState state = FishState::Swimming;
};

class FishSimulation final {
public:
  explicit FishSimulation(unsigned int seed = 1337U);

  void update(float delta_seconds);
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
};

} // namespace bettabyte::simulation
