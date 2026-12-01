#pragma once
#include "render/window.hpp"
#include <SDL2/SDL.h>

class Mouse {
public:
  Mouse(Window *window);

  int x() const;
  int y() const;

  void update();

private:
  int x_;
  int y_;
  Window *window_;
};