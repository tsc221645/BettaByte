#pragma once
#include "config/settings.h"
namespace bettabyte::rendering {
void draw_plants(const config::Settings::Plants &settings, float camera_distance, float aspect,
                 float time);
}
