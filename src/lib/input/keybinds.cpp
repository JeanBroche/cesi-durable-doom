#include "input/keybinds.hpp"

Keybinds::Keybinds(Keyboard *keyboard, GameController *gameController, Mouse *mouse)
    : keyboard_(keyboard), gameController_(gameController), mouse_(mouse) {}

void Keybinds::update() {
  std::lock_guard<std::recursive_mutex> lock(this->mutex_);
  this->keyboard_->update();
  this->gameController_->update();
  this->mouse_->update();
}

bool Keybinds::isActionPressed(KeybindAction action) const {
  std::lock_guard<std::recursive_mutex> lock(this->mutex_);
  auto keyboardIt = this->keyboard_keybinds_.find(action);
  if (keyboardIt != this->keyboard_keybinds_.end()) {
    if (this->keyboard_->isKeyPressed(keyboardIt->second)) {
      return true;
    }
  }

  auto gameControllerIt = this->game_controller_keybinds_.find(action);
  if (gameControllerIt != this->game_controller_keybinds_.end()) {
    // Check game controller input here
  }

  return false;
}

Keyboard *Keybinds::keyboard() const { return this->keyboard_; }
GameController *Keybinds::gameController() const { return this->gameController_; }
Mouse *Keybinds::mouse() const { return this->mouse_; }
