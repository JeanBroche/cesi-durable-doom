#pragma once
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