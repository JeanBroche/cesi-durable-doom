#include "game/player_control.hpp"

PlayerControl::PlayerControl(Player *player, Keybinds *keybinds) : player_(player), keybinds_(keybinds) {}

void PlayerControl::update() {
  if (this->keybinds_->isActionPressed(KeybindAction::MoveForward))
    this->player_->moveForward();
  if (this->keybinds_->isActionPressed(KeybindAction::MoveBackward))
    this->player_->moveBackward();
  if (this->keybinds_->isActionPressed(KeybindAction::MoveLeft))
    this->player_->moveLeft();
  if (this->keybinds_->isActionPressed(KeybindAction::MoveRight))
    this->player_->moveRight();
  if (this->keybinds_->isActionPressed(KeybindAction::TurnLeft))
    this->player_->turnLeft();
  if (this->keybinds_->isActionPressed(KeybindAction::TurnRight))
    this->player_->turnRight();
  if (this->keybinds_->isActionPressed(KeybindAction::IncreaseFov))
    this->player_->setFov(this->player_->fov() + 1);
  if (this->keybinds_->isActionPressed(KeybindAction::DecreaseFov))
    this->player_->setFov(this->player_->fov() - 1);
}
