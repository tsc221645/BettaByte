#include "plants/species.h"
#include "simulation/fish_simulation.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
void check(bool value, const char *message) {
  if (!value)
    throw std::runtime_error(message);
}
} // namespace
int main() {
  using namespace bettabyte;
  try {
    for (std::size_t i = 0; i < plants::species_ids.size(); ++i) {
      const auto species = static_cast<plants::Species>(i);
      check(plants::parse_species(plants::id(species)) == species, "Plant ID did not round trip");
      const auto &mesh = plants::mesh(species);
      check(!mesh.empty() && mesh.size() < 5000, "Plant mesh is empty or exceeds geometry budget");
      float top = 0;
      for (const auto &t : mesh)
        for (auto p : {t.a, t.b, t.c}) {
          check(std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z),
                "Non-finite plant vertex");
          top = std::max(top, p.y);
          check(plants::sway(p, 1, 0, 0).x == p.x, "Zero sway moved a plant");
          const auto moved = plants::sway(p, 2, 1, 1);
          check((moved - p).length() < 0.4F, "Sway detached plant geometry");
        }
      check(top > 0.5F && top < 3, "Plant height outside reference silhouette bounds");
      std::cout << plants::species_names[i] << ": " << mesh.size() << " triangles, height " << top
                << '\n';
    }
    check(!plants::parse_species("unknown"), "Unknown plant species accepted");
    // Compare projected geometry, including leaf depth: fish framing must not resize plants.
    for (std::size_t species = 0; species < plants::species_ids.size(); ++species) {
      const auto &geometry = plants::mesh(static_cast<plants::Species>(species));
      for (float aspect : {0.8F, 1280.0F / 720, 2.4F})
        for (float depth : {0.0F, 0.5F, 1.0F})
          for (float size : {0.2F, 1.0F, 2.0F})
            for (float distance : {6.0F, 9.0F, 14.0F, 24.0F}) {
              const auto reference = plants::place(0.32F, 0.91F, size, depth, 10, aspect);
              const auto placement = plants::place(0.32F, 0.91F, size, depth, distance, aspect);
              for (std::size_t i = 0; i < geometry.size(); i += 17)
                for (auto local : {geometry[i].a, geometry[i].b, geometry[i].c}) {
                  const auto original = reference.origin + local * reference.scale;
                  const auto actual = placement.origin + local * placement.scale;
                  check(std::abs(actual.x / (distance - actual.z) -
                                 original.x / (10 - original.z)) < 0.00001F &&
                            std::abs(actual.y / (distance - actual.z) -
                                     original.y / (10 - original.z)) < 0.00001F,
                        "Plant screen geometry changed with fish camera distance");
                }
            }
    }
    const simulation::Vec3 lo{-3.5F, -1.4F, -0.8F}, hi{3.5F, 0.5F, 0.8F};
    for (unsigned int seed : {42U, 1337U, 9876U}) {
      config::Settings::Fish options;
      options.mystery_mode = true;
      simulation::FishSimulation first(seed), second(seed);
      first.configure(options, lo, hi);
      second.configure(options, lo, hi);
      int completed = 0;
      float angle = 0;
      float roll_angle = 0, peak_yaw_rate = 0, peak_roll_rate = 0;
      int spin_steps = 0;
      simulation::Vec3 center{}, last_center{};
      bool previously_spinning = false;
      for (int step = 0; step < 36000; ++step) {
        const auto before = first.fish();
        first.update(1.0F / 60);
        second.update(1.0F / 60);
        const auto &f = first.fish();
        check((f.position - second.fish().position).length_squared() == 0 &&
                  (f.forward - second.fish().forward).length_squared() == 0,
              "Mystery mode lost seed determinism");
        check(f.roll == second.fish().roll, "Rolls lost seed determinism");
        check(f.position.x >= lo.x && f.position.x <= hi.x && f.position.y >= lo.y &&
                  f.position.y <= hi.y && f.position.z >= lo.z && f.position.z <= hi.z,
              "Mystery mode left safe bounds");
        check((f.forward - before.forward).length() < 0.17F, "Mystery turn snapped orientation");
        check(std::abs(std::remainder(f.roll - before.roll, 6.2831853F)) < 0.15F,
              "Roll snapped orientation");
        const bool spinning = f.state == simulation::FishState::Spinning;
        if (spinning && !previously_spinning) {
          center = f.position;
          angle = 0;
          roll_angle = 0;
          spin_steps = 0;
          peak_yaw_rate = 0;
          peak_roll_rate = 0;
          if (completed > 0)
            check((center - last_center).length() > 0.35F, "Mystery mode repeated the same stop");
        }
        if (spinning && previously_spinning) {
          check((f.position - center).length_squared() == 0 && f.velocity.length_squared() == 0,
                "Spin center drifted");
          angle += std::abs(std::remainder(std::atan2(f.forward.z, f.forward.x) -
                                               std::atan2(before.forward.z, before.forward.x),
                                           6.2831853F));
          const float roll_step = std::abs(std::remainder(f.roll - before.roll, 6.2831853F));
          roll_angle += roll_step;
          peak_roll_rate = std::max(peak_roll_rate, roll_step * 60);
          const float yaw_step = std::abs(std::remainder(
              std::atan2(f.forward.z, f.forward.x) - std::atan2(before.forward.z, before.forward.x),
              6.2831853F));
          peak_yaw_rate = std::max(peak_yaw_rate, yaw_step * 60);
          ++spin_steps;
        }
        if (!spinning && previously_spinning) {
          check(angle > 25.0F && angle < 44.1F,
                "Mystery spin did not complete four to seven turns");
          check(roll_angle > 12.4F && roll_angle < 25.3F,
                "Mystery mode did not complete two to four rolls");
          check(peak_yaw_rate > 7 && peak_roll_rate > 6 && spin_steps < 390,
                "Mystery rotations are not fast bursts");
          check(std::abs(f.roll) < 0.001F, "Completed rolls did not finish upright");
          ++completed;
          last_center = center;
        }
        previously_spinning = spinning;
      }
      check(completed >= 3, "Mystery mode did not repeat travel/spin cycles");
      // Disable during an actual spin; position must be preserved and normal travel resumes.
      for (int step = 0; step < 600 && first.fish().state == simulation::FishState::Spinning;
           ++step)
        first.update(1.0F / 60);
      for (int step = 0; step < 6000 && first.fish().state != simulation::FishState::Spinning;
           ++step)
        first.update(1.0F / 60);
      check(first.fish().state == simulation::FishState::Spinning,
            "Could not reach a spin for cancellation test");
      // Interrupt after leaving the upright pose, not only on the first spin frame.
      for (int i = 0; i < 30; ++i)
        first.update(1.0F / 60);
      check(std::abs(first.fish().roll) > 0.2F, "Fish never entered a visible roll");
      const auto position = first.fish().position;
      const float before_cancel_roll = first.fish().roll;
      options.mystery_mode = false;
      first.configure(options, lo, hi);
      check(first.fish().roll == before_cancel_roll, "Disabling Mystery mode snapped the roll");
      check((position - first.fish().position).length_squared() == 0,
            "Disabling Mystery mode teleported fish");
      for (int step = 0; step < 600; ++step) {
        first.update(1.0F / 60);
        check(first.fish().state != simulation::FishState::Spinning,
              "Mystery mode kept spinning after disable");
      }
      check((first.fish().position - position).length() > 0.2F, "Normal travel did not resume");
      check(std::abs(first.fish().roll) < 0.005F, "Interrupted roll did not recover upright");
      std::cout << "Mystery seed " << seed << ": " << completed << " completed spin stops\n";
    }
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
