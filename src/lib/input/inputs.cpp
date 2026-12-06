#include "input/inputs.hpp"

Inputs::Inputs(Window *window) {
  this->window_ = window;
  this->keyboard_ = new Keyboard();
  this->gameController_ = new GameController();
  this->mouse_ = new Mouse(window);
}

Inputs::~Inputs() {
  delete this->keyboard_;
  delete this->gameController_;
  delete this->mouse_;
}

void Inputs::update() {
  std::lock_guard<std::recursive_mutex> lock(this->mutex_);
  this->keyboard_->update();
  this->gameController_->update();
  this->mouse_->update();
}

bool Inputs::isActionPressed(KeybindAction action) const {
  std::lock_guard<std::recursive_mutex> lock(this->mutex_);
  auto keyboardIt = this->keyboardKeybinds_.find(action);
  if (keyboardIt != this->keyboardKeybinds_.end()) {
    if (this->keyboard_->isKeyPressed(keyboardIt->second)) {
      return true;
    }
  }

  auto gameControllerIt = this->gameControllerKeybinds_.find(action);
  if (gameControllerIt != this->gameControllerKeybinds_.end()) {
    // Check game controller input here
  }

  return false;
}

Keyboard *Inputs::keyboard() const { return this->keyboard_; }
GameController *Inputs::gameController() const { return this->gameController_; }
Mouse *Inputs::mouse() const { return this->mouse_; }

int Inputs::mouseX() const {
  std::lock_guard<std::recursive_mutex> lock(this->mutex_);
  return this->mouse_->x();
}

int Inputs::mouseY() const {
  std::lock_guard<std::recursive_mutex> lock(this->mutex_);
  return this->mouse_->y();
}