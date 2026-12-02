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