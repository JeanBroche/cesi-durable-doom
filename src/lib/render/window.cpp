#include "render/window.hpp"
#include "constants.hpp"
#include <stdexcept>

Window::Window(uint32_t width, uint32_t height) {
  if (SDL_Init(SDL_INIT_VIDEO) < 0)
    throw std::runtime_error("Failed to initialize SDL");
  this->window_ =
      SDL_CreateWindow(NAME, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_RESIZABLE);

  if (!this->window_)
    throw std::runtime_error("Failed to create SDL window");
}

Window::~Window() {
  if (this->window_) {
    SDL_DestroyWindow(this->window_);
    this->window_ = nullptr;
  }
  SDL_Quit();
}

SDL_Window *Window::get() const { return this->window_; }

int Window::width() const {
  int w;
  SDL_GetWindowSize(this->window_, &w, nullptr);
  return w;
}

int Window::height() const {
  int h;
  SDL_GetWindowSize(this->window_, nullptr, &h);
  return h;
}

void Window::setEventListener(SDL_EventType type, EventListener listener) { this->listeners_[type] = listener; }

void Window::handleEvents() {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    auto it = this->listeners_.find(static_cast<SDL_EventType>(e.type));
    if (it != this->listeners_.end()) {
      it->second(e);
    }
  }
}