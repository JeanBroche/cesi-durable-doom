#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <functional>
#include <map>

using EventListener = std::function<void(const SDL_Event&)>;

class Window {
public:
  Window(uint32_t width, uint32_t height);
  ~Window();

  SDL_Window* get() const;

  int width() const;
  int height() const;

  void addEventListener(SDL_EventType type, EventListener listener);
  void handleEvents();

private:
  SDL_Window* window_;
  std::map<SDL_EventType, EventListener> listeners_;
};