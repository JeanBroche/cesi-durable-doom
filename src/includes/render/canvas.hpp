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
  uint32_t width() const;
  uint32_t height() const;
  std::vector<Color> &pixels();

  void clear(const Color &color);

  void put(uint32_t x, uint32_t y, const Color &color);
  void rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, const Color &color, bool fill = true, int border_width = 1);
  void line(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, const Color &color, int width = 1);
  void circle(uint32_t x, uint32_t y, uint32_t r, const Color &color, bool fill = true, int border_width = 1);
  void ellipse(uint32_t x, uint32_t y, uint32_t rx, uint32_t ry, const Color &color, bool fill = true,
               int border_width = 1);
  void triangle(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint32_t x3, uint32_t y3, const Color &color,
                bool fill = true, int border_width = 1);

  void render();

private:
  uint32_t width_;
  uint32_t height_;
  std::vector<Color> pixels_;

  Window *window_;
  SDL_Renderer *renderer_;
  SDL_Texture *texture_;
};