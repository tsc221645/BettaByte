#pragma once

#include <cmath>

namespace bettabyte::simulation {

struct Vec3 final {
  float x = 0.0F;
  float y = 0.0F;
  float z = 0.0F;

  constexpr Vec3 operator+(const Vec3 &other) const {
    return {x + other.x, y + other.y, z + other.z};
  }
  constexpr Vec3 operator-(const Vec3 &other) const {
    return {x - other.x, y - other.y, z - other.z};
  }
  constexpr Vec3 operator*(const float scalar) const {
    return {x * scalar, y * scalar, z * scalar};
  }
  constexpr Vec3 &operator+=(const Vec3 &other) {
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
  }

  [[nodiscard]] float length_squared() const { return x * x + y * y + z * z; }
  [[nodiscard]] float length() const { return std::sqrt(length_squared()); }
  [[nodiscard]] Vec3 normalized() const {
    const float magnitude = length();
    return magnitude > 0.0001F ? *this * (1.0F / magnitude) : Vec3{};
  }
};

constexpr Vec3 operator*(const float scalar, const Vec3 &value) { return value * scalar; }

} // namespace bettabyte::simulation
