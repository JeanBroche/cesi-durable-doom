#include "utils/vec2.hpp"
#include <cmath>

Vec2::Vec2() : x(0), y(0) {}
Vec2::Vec2(float x, float y) : x(x), y(y) {}

Vec2 Vec2::operator+(const Vec2 &other) const { return Vec2(this->x + other.x, this->y + other.y); }
Vec2 Vec2::operator+(float scalar) const { return Vec2(this->x + scalar, this->y + scalar); }
Vec2 Vec2::operator+=(const Vec2 &other) {
  this->x += other.x;
  this->y += other.y;
  return *this;
}
Vec2 Vec2::operator+=(const float scalar) {
  this->x += scalar;
  this->y += scalar;
  return *this;
}
Vec2 Vec2::operator-(const Vec2 &other) const { return Vec2(this->x - other.x, this->y - other.y); }
Vec2 Vec2::operator-(float scalar) const { return Vec2(this->x - scalar, this->y - scalar); }
Vec2 Vec2::operator-=(const Vec2 &other) {
  this->x -= other.x;
  this->y -= other.y;
  return *this;
}
Vec2 Vec2::operator-=(const float scalar) {
  this->x -= scalar;
  this->y -= scalar;
  return *this;
}
Vec2 Vec2::operator*(float scalar) const { return Vec2(this->x * scalar, this->y * scalar); }
Vec2 Vec2::operator*=(float scalar) {
  this->x *= scalar;
  this->y *= scalar;
  return *this;
}
Vec2 Vec2::operator/(float scalar) const { return Vec2(this->x / scalar, this->y / scalar); }
Vec2 Vec2::operator/=(float scalar) {
  this->x /= scalar;
  this->y /= scalar;
  return *this;
}
bool Vec2::operator==(const Vec2 &other) const { return this->x == other.x && this->y == other.y; }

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