#include "utils/vec2.hpp"
#include <cmath>

float Vec2::length() const { return std::sqrt(this->x * this->x + this->y * this->y); }
Vec2 Vec2::normalized() const {
  float len = this->length();
  if (len == 0)
    return Vec2(0, 0);
  return Vec2(this->x / len, this->y / len);
}
Vec2 Vec2::rotated(float angle) const {
  float cosA = std::cos(angle);
  float sinA = std::sin(angle);
  return Vec2(this->x * cosA - this->y * sinA, this->x * sinA + this->y * cosA);
}
Vec2 Vec2::fromAngle(float angle) { return Vec2(std::cos(angle), std::sin(angle)); }
