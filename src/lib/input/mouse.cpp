#include "input/mouse.hpp"

Mouse::Mouse(Window *window) : x_(0), y_(0), window_(window) {}

int Mouse::x() const { return this->x_; }
int Mouse::y() const { return this->y_; }

void Mouse::update() {
  int x, y;
  SDL_GetMouseState(&x, &y);
  this->x_ = x;
  this->y_ = y;
}