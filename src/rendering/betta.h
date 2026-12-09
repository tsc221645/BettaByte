#pragma once

#include "simulation/fish_simulation.h"

namespace bettabyte::rendering {
// Original procedural geometry, animated without per-frame heap allocations.
void draw_betta(const simulation::Fish &fish, const config::Settings::Fish &settings);
} // namespace bettabyte::rendering
