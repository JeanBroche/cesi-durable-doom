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
  SDL_Keycode keys_[SDL_NUM_SCANCODES];
  std::map<SDL_Keycode, KeyboardEventListener> listeners_;
};