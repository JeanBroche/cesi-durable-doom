#pragma once

struct Vec2 {
  float x;
  float y;

  Vec2();
  Vec2(float x, float y);

  Vec2 operator+(const Vec2 &other) const;
  Vec2 operator+(const float scalar) const;
  Vec2 operator+=(const Vec2 &other);
  Vec2 operator+=(const float scalar);
  Vec2 operator-(const Vec2 &other) const;
  Vec2 operator-(const float scalar) const;
  Vec2 operator-=(const Vec2 &other);
  Vec2 operator-=(const float scalar);
  Vec2 operator*(float scalar) const;
  Vec2 operator*=(float scalar);
  Vec2 operator/(float scalar) const;
  Vec2 operator/=(float scalar);
  bool operator==(const Vec2 &other) const;

  float length() const;
  Vec2 normalized() const;
  Vec2 rotated(float angle) const;

  static Vec2 fromAngle(float angle);
};

// Inline: these are called for every pixel, across several .cpp files
inline Vec2::Vec2() : x(0), y(0) {}
inline Vec2::Vec2(float x, float y) : x(x), y(y) {}
inline Vec2 Vec2::operator+(const Vec2 &other) const { return Vec2(this->x + other.x, this->y + other.y); }
inline Vec2 Vec2::operator+(float scalar) const { return Vec2(this->x + scalar, this->y + scalar); }
inline Vec2 Vec2::operator+=(const Vec2 &other) {
  this->x += other.x;
  this->y += other.y;
  return *this;
}
inline Vec2 Vec2::operator+=(const float scalar) {
  this->x += scalar;
  this->y += scalar;
  return *this;
}
inline Vec2 Vec2::operator-(const Vec2 &other) const { return Vec2(this->x - other.x, this->y - other.y); }
inline Vec2 Vec2::operator-(float scalar) const { return Vec2(this->x - scalar, this->y - scalar); }
inline Vec2 Vec2::operator-=(const Vec2 &other) {
  this->x -= other.x;
  this->y -= other.y;
  return *this;
}
inline Vec2 Vec2::operator-=(const float scalar) {
  this->x -= scalar;
  this->y -= scalar;
  return *this;
}
inline Vec2 Vec2::operator*(float scalar) const { return Vec2(this->x * scalar, this->y * scalar); }
inline Vec2 Vec2::operator*=(float scalar) {
  this->x *= scalar;
  this->y *= scalar;
  return *this;
}
inline Vec2 Vec2::operator/(float scalar) const { return Vec2(this->x / scalar, this->y / scalar); }
inline Vec2 Vec2::operator/=(float scalar) {
  this->x /= scalar;
  this->y /= scalar;
  return *this;
}
inline bool Vec2::operator==(const Vec2 &other) const { return this->x == other.x && this->y == other.y; }
