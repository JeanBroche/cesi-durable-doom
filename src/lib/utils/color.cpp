#include "utils/color.hpp"
#include <algorithm>

Color::Color(uint32_t c) : c_(c) {}
Color::Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a) : c_((a << 24) | (r << 16) | (g << 8) | b) {}

uint32_t Color::get() const { return c_; }
uint8_t Color::r() const { return (c_ >> 16) & 0xFF; }
uint8_t Color::g() const { return (c_ >> 8) & 0xFF; }
uint8_t Color::b() const { return c_ & 0xFF; }
uint8_t Color::a() const { return (c_ >> 24) & 0xFF; }

Color Color::operator+(const Color &other) const {
  return Color(r() + other.r(), g() + other.g(), b() + other.b(), a() + other.a());
}
Color Color::operator+=(const Color &other) {
  c_ = Color(r() + other.r(), g() + other.g(), b() + other.b(), a() + other.a()).get();
  return *this;
}
Color Color::operator-(const Color &other) const {
  return Color(r() - other.r(), g() - other.g(), b() - other.b(), a() - other.a());
}
Color Color::operator-=(const Color &other) {
  c_ = Color(r() - other.r(), g() - other.g(), b() - other.b(), a() - other.a()).get();
  return *this;
}
Color Color::operator*(float s) const {
  return Color(std::clamp(static_cast<int>(r() * s), 0, 255), std::clamp(static_cast<int>(g() * s), 0, 255),
               std::clamp(static_cast<int>(b() * s), 0, 255), std::clamp(static_cast<int>(a() * s), 0, 255));
}
Color Color::operator*=(float s) {
  c_ = Color(std::clamp(static_cast<int>(r() * s), 0, 255), std::clamp(static_cast<int>(g() * s), 0, 255),
             std::clamp(static_cast<int>(b() * s), 0, 255), std::clamp(static_cast<int>(a() * s), 0, 255))
           .get();
  return *this;
}
Color Color::operator/(float s) const {
  return Color(std::clamp(static_cast<int>(r() / s), 0, 255), std::clamp(static_cast<int>(g() / s), 0, 255),
               std::clamp(static_cast<int>(b() / s), 0, 255), std::clamp(static_cast<int>(a() / s), 0, 255));
}
Color Color::operator/=(float s) {
  c_ = Color(std::clamp(static_cast<int>(r() / s), 0, 255), std::clamp(static_cast<int>(g() / s), 0, 255),
             std::clamp(static_cast<int>(b() / s), 0, 255), std::clamp(static_cast<int>(a() / s), 0, 255))
           .get();
  return *this;
}

Color::operator uint32_t() const { return c_; }

Color Color::transparent() { return Color(0, 0, 0, 0); }
Color Color::white() { return Color(255, 255, 255, 255); }
Color Color::black() { return Color(0, 0, 0, 255); }
Color Color::red() { return Color(255, 0, 0, 255); }
Color Color::green() { return Color(0, 255, 0, 255); }
Color Color::blue() { return Color(0, 0, 255, 255); }