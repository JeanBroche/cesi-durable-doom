#include "utils/color.hpp"
#include <algorithm>

Color Color::transparent() { return Color(0, 0, 0, 0); }
Color Color::white() { return Color(255, 255, 255, 255); }
Color Color::black() { return Color(0, 0, 0, 255); }
Color Color::red() { return Color(255, 0, 0, 255); }
Color Color::green() { return Color(0, 255, 0, 255); }
Color Color::blue() { return Color(0, 0, 255, 255); }
