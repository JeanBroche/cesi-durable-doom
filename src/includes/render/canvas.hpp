#pragma once
#include "utils/color.hpp"
#include "window.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <map>
#include <shared_mutex>
#include <string>
#include <vector>

using Pixels = std::vector<Color>;

class Canvas {
public:
  Canvas(Window *window);
  ~Canvas();
  int width() const;
  int height() const;
  Pixels &pixels();

  void clear(const Color &color);

  void put(int x, int y, const Color &color);
  void rect(int x, int y, int w, int h, const Color &color, bool fill = true, int border_width = 1);
  void line(int x1, int y1, int x2, int y2, const Color &color, int width = 1);
  void circle(int x, int y, int r, const Color &color, bool fill = true, int border_width = 1);
  void ellipse(int x, int y, int rx, int ry, const Color &color, bool fill = true, int border_width = 1);
  void triangle(int x1, int y1, int x2, int y2, int x3, int y3, const Color &color, bool fill = true,
                int border_width = 1);
  void bulk(Pixels &pixels, int x, int y, int w, int h);
  void text(const std::string &text, Color color, int x, int y, int size = 8);

  void adjustBrightness(float factor);

  void render();

  void resize(int width, int height);
  void setQuality(float quality);
  float quality() const;

  int x(int x) const;
  int y(int y) const;
  int px(int x) const;
  int py(int y) const;

private:
  float quality_; // 0 = low, 1 = high
  float pendingQuality_;
  bool resizePending_;
  int width_;
  int height_;
  Pixels pixels_;

  TTF_Font *font(int size);
  std::map<int, TTF_Font *> fonts_;

  Window *window_;
  SDL_Renderer *renderer_;
  SDL_Texture *texture_;

  mutable std::shared_mutex mutex_;
};