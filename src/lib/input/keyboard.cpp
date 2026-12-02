#include "input/keyboard.hpp"

Keyboard::Keyboard() : keys_{} {}

void Keyboard::update() {
  const Uint8* state = SDL_GetKeyboardState(nullptr);
  for (int i = 0; i < SDL_NUM_SCANCODES; ++i) {
    this->keys_[i] = state[i] ? SDL_GetKeyFromScancode(static_cast<SDL_Scancode>(i)) : SDLK_UNKNOWN;
  }

  for (const auto& [key, listener] : this->listeners_) {
    if (this->isKeyPressed(key)) {
      listener();
    }
  }
}

bool Keyboard::isKeyPressed(SDL_Keycode key) const {
  for (int i = 0; i < SDL_NUM_SCANCODES; ++i) {
    if (this->keys_[i] == key) {
      return true;
    }
  }
  return false;
}

void Keyboard::setEventListener(SDL_Keycode key, KeyboardEventListener listener) {
  this->listeners_[key] = listener;
}