#pragma once
#include <algorithm>
#include <cstdint>

class Color {
public:
  Color(uint32_t c);
  Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);

  uint32_t get() const;
  uint8_t r() const;
  uint8_t g() const;
  uint8_t b() const;
  uint8_t a() const;

  Color operator+(const Color &other) const;
  Color operator+=(const Color &other);
  Color operator-(const Color &other) const;
  Color operator-=(const Color &other);
  Color operator*(float s) const;
  Color operator*=(float s);
  Color operator/(float s) const;
  Color operator/=(float s);

  operator uint32_t() const;

  static Color transparent();
  static Color white();
  static Color black();
  static Color red();
  static Color green();
  static Color blue();

private:
  uint32_t c_;
};

inline Color rgb(uint32_t r, uint32_t g, uint32_t b) { return Color(r, g, b); }
inline Color rgba(uint32_t r, uint32_t g, uint32_t b, uint32_t a) { return Color(r, g, b, a); }

// Inline: these are called for every pixel, across several .cpp files
inline Color::Color(uint32_t c) : c_(c) {}
inline Color::Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a) : c_((a << 24) | (r << 16) | (g << 8) | b) {}
inline uint32_t Color::get() const { return c_; }
inline uint8_t Color::r() const { return (c_ >> 16) & 0xFF; }
inline uint8_t Color::g() const { return (c_ >> 8) & 0xFF; }
inline uint8_t Color::b() const { return c_ & 0xFF; }
inline uint8_t Color::a() const { return (c_ >> 24) & 0xFF; }
inline Color Color::operator+(const Color &other) const {
  return Color(
      std::clamp(static_cast<int>(r() + other.r()), 0, 255), std::clamp(static_cast<int>(g() + other.g()), 0, 255),
      std::clamp(static_cast<int>(b() + other.b()), 0, 255), std::clamp(static_cast<int>(a() + other.a()), 0, 255));
}
inline Color Color::operator+=(const Color &other) {
  c_ = this->operator+(other).get();
  return *this;
}
inline Color Color::operator-(const Color &other) const {
  return Color(
      std::clamp(static_cast<int>(r() - other.r()), 0, 255), std::clamp(static_cast<int>(g() - other.g()), 0, 255),
      std::clamp(static_cast<int>(b() - other.b()), 0, 255), std::clamp(static_cast<int>(a() - other.a()), 0, 255));
}
inline Color Color::operator-=(const Color &other) {
  c_ = this->operator-(other).get();
  return *this;
}
inline Color Color::operator*(float s) const {
  return Color(std::clamp(static_cast<int>(r() * s), 0, 255), std::clamp(static_cast<int>(g() * s), 0, 255),
               std::clamp(static_cast<int>(b() * s), 0, 255), std::clamp(static_cast<int>(a() * s), 0, 255));
}
inline Color Color::operator*=(float s) {
  c_ = this->operator*(s).get();
  return *this;
}
inline Color Color::operator/(float s) const {
  return Color(std::clamp(static_cast<int>(r() / s), 0, 255), std::clamp(static_cast<int>(g() / s), 0, 255),
               std::clamp(static_cast<int>(b() / s), 0, 255), std::clamp(static_cast<int>(a() / s), 0, 255));
}
inline Color Color::operator/=(float s) {
  c_ = this->operator/(s).get();
  return *this;
}
inline Color::operator uint32_t() const { return c_; }
