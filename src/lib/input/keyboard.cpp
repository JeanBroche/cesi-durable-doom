#include "input/keyboard.hpp"

Keyboard::Keyboard() : state_(SDL_GetKeyboardState(nullptr)) {}

void Keyboard::update() {
  for (const auto &[key, listener] : this->listeners_) {
    if (this->isKeyPressed(key)) {
      listener();
    }
  }
}

bool Keyboard::isKeyPressed(SDL_Keycode key) const {
  SDL_Scancode scancode = SDL_GetScancodeFromKey(key);
  if (scancode == SDL_SCANCODE_UNKNOWN)
    return false;

  return this->state_[scancode] != 0;
}

void Keyboard::setEventListener(SDL_Keycode key, KeyboardEventListener listener) { this->listeners_[key] = listener; }