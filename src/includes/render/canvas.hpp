#pragma once
#include "utils/color.hpp"
#include "window.hpp"
#include <SDL2/SDL.h>
#include <cstdint>
#include <vector>

#define SIZE_SCALE 4

class Canvas {
public:
  Canvas(Window *window);
  int width() const;
  int height() const;
  std::vector<Color> &pixels();

  void clear(const Color &color);

  void put(int x, int y, const Color &color);
  void rect(int x, int y, int w, int h, const Color &color, bool fill = true, int border_width = 1);
  void line(int x1, int y1, int x2, int y2, const Color &color, int width = 1);
  void circle(int x, int y, int r, const Color &color, bool fill = true, int border_width = 1);
  void ellipse(int x, int y, int rx, int ry, const Color &color, bool fill = true, int border_width = 1);
  void triangle(int x1, int y1, int x2, int y2, int x3, int y3, const Color &color, bool fill = true,
                int border_width = 1);

  void render();

private:
  int width_;
  int height_;
  std::vector<Color> pixels_;

  Window *window_;
  SDL_Renderer *renderer_;
  SDL_Texture *texture_;
};