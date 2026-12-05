#include "game/player_control.hpp"

PlayerControl::PlayerControl(Player *player, Inputs *keybinds) : player_(player), inputs_(keybinds) {}

void PlayerControl::update() {
  if (this->inputs_->isActionPressed(KeybindAction::MoveForward))
    this->player_->moveForward();
  if (this->inputs_->isActionPressed(KeybindAction::MoveBackward))
    this->player_->moveBackward();
  if (this->inputs_->isActionPressed(KeybindAction::MoveLeft))
    this->player_->moveLeft();
  if (this->inputs_->isActionPressed(KeybindAction::MoveRight))
    this->player_->moveRight();
  if (this->inputs_->isActionPressed(KeybindAction::TurnLeft))
    this->player_->turnLeft();
  if (this->inputs_->isActionPressed(KeybindAction::TurnRight))
    this->player_->turnRight();
  if (this->inputs_->isActionPressed(KeybindAction::IncreaseFov))
    this->player_->setFov(this->player_->fov() + 1);
  if (this->inputs_->isActionPressed(KeybindAction::DecreaseFov))
    this->player_->setFov(this->player_->fov() - 1);
}
