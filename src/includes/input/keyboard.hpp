#pragma once
#include <SDL2/SDL.h>
#include <functional>
#include <map>

using KeyboardEventListener = std::function<void()>;

class Keyboard {
public:
  Keyboard();

  void update();

  bool isKeyPressed(SDL_Keycode key) const;

  void setEventListener(SDL_Keycode key, KeyboardEventListener listener);

private:
  const Uint8 *state_;
  std::map<SDL_Keycode, KeyboardEventListener> listeners_;
};